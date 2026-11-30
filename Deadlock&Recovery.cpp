//-THANH VIEN 3: DEADLOCK + PHUC HOI-
//TODO M3-1: Dung Work/Finish với Available, Allocation và Request
DetectionResult deadlockDetection(const State& s) {
    DetectionResult result;
    int n = s.n;
    int m = s.m;
    vector<int> work = s.available;
    vector<bool> finish(n, false);
    //Kiểm tra các điều kiện ban đầu
    for (int i = 0; i < n; ++i) {
        if (s.terminated[i]) {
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
            finish[i] = true; //Tiến trình ko giữ tài nguyên nào coi như hoàn thành ban đầu
        }
    }
    //Vòng lặp mô phỏng giải quyết yêu cầu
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
                    result.trace.push_back("P" + to_string(i) + " hoàn thành và trả lại tài nguyên.");
                }
            }
        }
    } while (progress);
    //Xác định các tiến trình bị Deadlock
    for (int i = 0; i < n; ++i) {
        if (!finish[i] && !s.terminated[i]) {
            result.deadlocked.push_back(i);
            result.trace.push_back("Phát hiện tiến trình P" + to_string(i) + " bị Deadlock[cite: 1].");
        }
    }

    return result;
}
//TODO M3-2: Tạo cạnh Pi -> Pj nếu Pi đang cho tài nguyên do Pj giữ
vector<pair<int, int>> buildWaitForEdges(const State& s) {
    vector<pair<int, int>> edges;
    int n = s.n;
    int m = s.m;

    for (int i = 0; i < n; ++i) {
        if (s.terminated[i]) continue;
        for (int j = 0; j < m; ++j) {
            if (s.request[i][j] > 0) {
                for (int k = 0; k < n; ++k) {
                    if (i != k && !s.terminated[k] && s.allocation[k][j] > 0) {
                        pair<int, int> edge = { i, k };
                        //Tránh thêm trùng cạnh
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
//TODO M3-3: Mô phỏng kết thúc 1 tiến trình và giải phóng Allocation của nó
void recoverTerminate(State& s, int processId) {
    if (processId < 0 || processId >= s.n || s.terminated[processId]) {
        return;
    }
    for (int j = 0; j < s.m; ++j) {
        s.available[j] += s.allocation[processId][j];
        s.allocation[processId][j] = 0;
        s.request[processId][j] = 0;
    }
    s.terminated[processId] = true;
}