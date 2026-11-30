#include "../Khung_code.cpp"

#include <cassert>
#include <iostream>

int main() {
    // Test 1: Du lieu mau kinh dien cua Banker phai co chuoi an toan.
    State banker;
    banker.n = 5;
    banker.m = 3;
    banker.available = {3, 3, 2};
    banker.maximum = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };
    banker.allocation = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    SafetyResult safety = bankerSafety(banker);
    assert(safety.safe);
    assert((safety.sequence == std::vector<int>{1, 3, 4, 0, 2}));

    // Test 2: Yeu cau hop le cua P1 duoc chap nhan tren ban sao trang thai.
    RequestResult request = requestResources(banker, 1, {1, 0, 2});
    assert(request.accepted);
    assert(!request.trace.empty());

    // Test 3: Hai tien trinh cho tai nguyen cua nhau thi bi phat hien deadlock.
    State deadlock;
    deadlock.n = 2;
    deadlock.m = 2;
    deadlock.available = {0, 0};
    deadlock.allocation = {{1, 0}, {0, 1}};
    deadlock.request = {{0, 1}, {1, 0}};

    DetectionResult detection = deadlockDetection(deadlock);
    assert((detection.deadlocked == std::vector<int>{0, 1}));

    std::vector<std::pair<int, int>> edges = buildWaitForEdges(deadlock);
    assert(edges.size() == 2);

    // Test 4: Thu hoi P0 phai tra lai tai nguyen va xoa Allocation/Request cua P0.
    recoverTerminate(deadlock, 0);
    assert(deadlock.available[0] == 1);
    assert(deadlock.allocation[0][0] == 0);
    assert(deadlock.request[0][1] == 0);
    assert(deadlock.terminated[0]);

    std::cout << "Tat ca kiem thu core deu PASS.\n";
    return 0;
}
