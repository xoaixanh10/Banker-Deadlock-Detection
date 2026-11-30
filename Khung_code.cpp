#ifndef KHUNG_CODE_CPP_INCLUDED
#define KHUNG_CODE_CPP_INCLUDED

#include <string>
#include <utility>
#include <vector>

// Struct State: Luu toan bo du lieu va trang thai hien tai cua he thong.
struct State {
    int n = 0;                         // So luong tien trinh
    int m = 0;                         // So luong loai tai nguyen

    std::vector<int> available;        // So tai nguyen con trong cua moi loai
    std::vector<std::vector<int>> allocation; // Ma tran tai nguyen da cap phat cho cac tien trinh
    std::vector<std::vector<int>> maximum;    // Ma tran nhu cau tai nguyen toi da cua cac tien trinh
    std::vector<std::vector<int>> request;    // Ma tran yeu cau tai nguyen dang cho cua cac tien trinh

    int bankerPid = -1;                 // ID cua tien trinh dang gui yeu cau trong Banker
    std::vector<int> bankerRequest;     // Vector tai nguyen ma tien trinh do dang yeu cau
    std::vector<bool> terminated;       // Danh dau tien trinh da bi ket thuc trong mo phong phuc hoi
};

// Struct SafetyResult: Luu ket qua cua thuat toan Banker Safety.
struct SafetyResult {
    bool safe = false;                  // true neu he thong an toan, false neu khong an toan
    std::vector<int> sequence;          // Luu chuoi an toan neu tim duoc
    std::vector<std::string> trace;     // Luu nhat ky cac buoc thuc hien thuat toan
    std::vector<int> unfinished;        // Luu danh sach tien trinh chua hoan thanh
};

// Struct DetectionResult: Luu ket qua cua thuat toan Deadlock Detection.
struct DetectionResult {
    std::vector<int> deadlocked;        // Danh sach ID cac tien trinh bi deadlock
    std::vector<std::string> trace;     // Luu nhat ky cac buoc phat hien deadlock
};

// Ket qua trung gian de giao dien nhan thong diep cua Banker Request.
struct RequestResult {
    bool accepted = false;
    std::vector<std::string> trace;
};

// ============================================================================
// THANH VIEN 2: BANKER
// Cac ham duoc dat truc tiep trong header va danh dau inline de co the dung
// trong nhieu file .cpp ma khong bi loi multiple definition.
// ============================================================================

// Tinh ma tran Need tu Max va Allocation cho tung tien trinh va loai tai nguyen.
inline std::vector<std::vector<int>> calculateNeed(const State& s) {
    int n = static_cast<int>(s.maximum.size());
    int m = static_cast<int>(s.available.size());
    std::vector<std::vector<int>> Need(n, std::vector<int>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            Need[i][j] = s.maximum[i][j] - s.allocation[i][j];
        }
    }

    return Need;
}

// Kiem tra trang thai an toan bang Banker Safety va tra ve safe sequence neu co.
inline SafetyResult bankerSafety(const State& s) {
    int n = static_cast<int>(s.allocation.size());
    int m = static_cast<int>(s.available.size());
    std::vector<std::vector<int>> Need = calculateNeed(s);
    std::vector<int> Work = s.available;
    std::vector<bool> Finish(n, false);
    SafetyResult result;

    int count = 0;
    bool found;
    do {
        found = false;
        for (int p = 0; p < n; p++) {
            if (!Finish[p]) {
                bool canRun = true;
                for (int j = 0; j < m; j++) {
                    if (Need[p][j] > Work[j]) {
                        canRun = false;
                        break;
                    }
                }

                if (canRun) {
                    for (int j = 0; j < m; j++) {
                        Work[j] += s.allocation[p][j];
                    }
                    result.sequence.push_back(p);
                    Finish[p] = true;
                    found = true;
                    count++;
                    result.trace.push_back("P" + std::to_string(p) + " có thể hoàn thành và trả lại tài nguyên.");
                }
            }
        }
    } while (found);

    result.safe = (count == n);

    for (int p = 0; p < n; p++) {
        if (!Finish[p]) {
            result.unfinished.push_back(p);
        }
    }

    if (result.safe) {
        result.trace.push_back("Hệ thống đang ở trạng thái an toàn.");
    } else {
        result.trace.push_back("Hệ thống không ở trạng thái an toàn.");
    }

    return result;
}

// Thu cap phat tai nguyen cho mot tien trinh va chi chap nhan neu trang thai sau cap phat van an toan.
inline bool bankerRequestAccepted(const State& s, std::string& explanation) {
    int p = s.bankerPid;
    int m = static_cast<int>(s.available.size());

    if (p < 0 || p >= static_cast<int>(s.allocation.size())) {
        explanation = "Lỗi: Mã tiến trình gửi Request không hợp lệ.";
        return false;
    }
    if (static_cast<int>(s.bankerRequest.size()) != m) {
        explanation = "Lỗi: Kích thước Request không khớp với số loại tài nguyên.";
        return false;
    }

    std::vector<std::vector<int>> Need = calculateNeed(s);

    for (int j = 0; j < m; j++) {
        if (s.bankerRequest[j] > Need[p][j]) {
            explanation = "Lỗi: Vượt quá Need";
            return false;
        }
        if (s.bankerRequest[j] > s.available[j]) {
            explanation = "Đợi: Không đủ Available";
            return false;
        }
    }

    State s_copy = s;
    for (int j = 0; j < m; j++) {
        s_copy.available[j] -= s.bankerRequest[j];
        s_copy.allocation[p][j] += s.bankerRequest[j];
    }

    if (bankerSafety(s_copy).safe) {
        explanation = "Chấp nhận: Hệ thống an toàn";
        return true;
    }

    explanation = "Từ chối: Gây mất an toàn (Deadlock)";
    return false;
}

// Ham ket noi giua giao dien Qt va ham Banker Request cua thanh vien 2.
inline RequestResult requestResources(const State& s, int processId, const std::vector<int>& request) {
    State requestState = s;
    requestState.bankerPid = processId;
    requestState.bankerRequest = request;

    std::string explanation;
    RequestResult result;
    result.accepted = bankerRequestAccepted(requestState, explanation);
    result.trace.push_back("P" + std::to_string(processId) + ": " + explanation);
    return result;
}

// ============================================================================
// THANH VIEN 3: DEADLOCK + PHUC HOI
// ============================================================================

// Phat hien cac tien trinh bi deadlock dua tren Available, Allocation va Request.
inline DetectionResult deadlockDetection(const State& s) {
    DetectionResult result;
    int n = s.n;
    int m = s.m;
    std::vector<int> work = s.available;
    std::vector<bool> finish(n, false);

    // Kiem tra cac dieu kien ban dau.
    for (int i = 0; i < n; ++i) {
        bool isTerminated = (i < static_cast<int>(s.terminated.size()) && s.terminated[i]);
        if (isTerminated) {
            finish[i] = true;
            continue;
        }

        bool hasAllocation = false;
        for (int j = 0; j < m; ++j) {
            if (s.allocation[i][j] > 0) {
                hasAllocation = true;
                break;
            }
        }
        if (!hasAllocation) {
            finish[i] = true; // Tien trinh khong giu tai nguyen nao duoc coi nhu hoan thanh ban dau.
        }
    }

    // Vong lap mo phong giai quyet yeu cau.
    bool progress;
    do {
        progress = false;
        for (int i = 0; i < n; ++i) {
            if (!finish[i]) {
                bool canRun = true;
                for (int j = 0; j < m; ++j) {
                    if (s.request[i][j] > work[j]) {
                        canRun = false;
                        break;
                    }
                }

                if (canRun) {
                    for (int j = 0; j < m; ++j) {
                        work[j] += s.allocation[i][j];
                    }
                    finish[i] = true;
                    progress = true;
                    result.trace.push_back("P" + std::to_string(i) + " hoàn thành và trả lại tài nguyên.");
                }
            }
        }
    } while (progress);

    // Xac dinh cac tien trinh bi Deadlock.
    for (int i = 0; i < n; ++i) {
        bool isTerminated = (i < static_cast<int>(s.terminated.size()) && s.terminated[i]);
        if (!finish[i] && !isTerminated) {
            result.deadlocked.push_back(i);
            result.trace.push_back("Phát hiện tiến trình P" + std::to_string(i) + " bị Deadlock[cite: 1].");
        }
    }

    return result;
}

// Tao cac canh Pi -> Pj de bieu dien quan he Pi dang cho tai nguyen do Pj giu.
inline std::vector<std::pair<int, int>> buildWaitForEdges(const State& s) {
    std::vector<std::pair<int, int>> edges;
    int n = s.n;
    int m = s.m;

    for (int i = 0; i < n; ++i) {
        bool processITerminated = (i < static_cast<int>(s.terminated.size()) && s.terminated[i]);
        if (processITerminated) continue;

        for (int j = 0; j < m; ++j) {
            if (s.request[i][j] > 0) {
                for (int k = 0; k < n; ++k) {
                    bool processKTerminated = (k < static_cast<int>(s.terminated.size()) && s.terminated[k]);
                    if (i != k && !processKTerminated && s.allocation[k][j] > 0) {
                        std::pair<int, int> edge = { i, k };

                        // Tranh them trung canh.
                        bool existed = false;
                        for (const auto& e : edges) {
                            if (e.first == edge.first && e.second == edge.second) {
                                existed = true;
                                break;
                            }
                        }

                        if (!existed) {
                            edges.push_back(edge);
                        }
                    }
                }
            }
        }
    }

    return edges;
}

// Mo phong ket thuc mot tien trinh va tra lai Available cac tai nguyen tien trinh do dang giu.
inline void recoverTerminate(State& s, int processId) {
    if (processId < 0 || processId >= s.n) {
        return;
    }

    if (static_cast<int>(s.terminated.size()) < s.n) {
        s.terminated.resize(s.n, false);
    }

    if (s.terminated[processId]) {
        return;
    }

    for (int j = 0; j < s.m; ++j) {
        s.available[j] += s.allocation[processId][j];
        s.allocation[processId][j] = 0;
        s.request[processId][j] = 0;
    }

    s.terminated[processId] = true;
}

// ============================================================================
// THANH VIEN 5: CSV + TEST + BENCHMARK
// Cac ham nay duoc trien khai trong M5.cpp.
// ============================================================================
bool loadCsv(const std::string& fileName, State& s, std::string& error);
bool exportTraceCsv(const std::string& fileName, const std::vector<std::string>& trace);
void runTests();
void runBenchmark();

#endif // KHUNG_CODE_CPP_INCLUDED
