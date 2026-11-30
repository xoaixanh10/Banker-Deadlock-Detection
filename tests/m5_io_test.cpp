#include "../Khung_code.cpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::filesystem::path base = std::filesystem::temp_directory_path() / "banker_deadlock_m5_io_test";
    const std::filesystem::path validCsv = base.string() + "_valid.csv";
    const std::filesystem::path invalidCsv = base.string() + "_invalid.csv";
    const std::filesystem::path traceCsv = base.string() + "_trace.csv";

    {
        std::ofstream file(validCsv);
        file << "[Available]\n2,1\n"
             << "[Max]\n2,1\n1,1\n"
             << "[Allocation]\n1,0\n0,1\n"
             << "[Request]\n0,1\n1,0\n";
    }

    State state;
    std::string error;
    assert(loadCsv(validCsv.string(), state, error));
    assert(state.n == 2 && state.m == 2);
    assert(state.available == std::vector<int>({2, 1}));
    assert(state.allocation.size() == 2 && state.maximum.size() == 2 && state.request.size() == 2);
    assert(state.terminated == std::vector<bool>({false, false}));

    {
        std::ofstream file(invalidCsv);
        file << "[Available]\n2,1\n"
             << "[Max]\n2,1\n1,1\n"
             << "[Allocation]\n1,0\n0,1\n"
             << "[Request]\n0,1\n1\n";
    }
    State invalidState;
    assert(!loadCsv(invalidCsv.string(), invalidState, error));

    const std::vector<std::string> trace = {"Process P0 completed", "Resources returned, state safe"};
    assert(exportTraceCsv(traceCsv.string(), trace));
    std::ifstream exported(traceCsv);
    std::string firstLine;
    std::getline(exported, firstLine);
    assert(firstLine == "Step,Description");
    std::string secondLine;
    std::getline(exported, secondLine);
    assert(secondLine.find("1,Process P0 completed") == 0);

    std::filesystem::remove(validCsv);
    std::filesystem::remove(invalidCsv);
    std::filesystem::remove(traceCsv);

    std::cout << "M5 CSV IO tests: PASS.\n";
    return 0;
}
