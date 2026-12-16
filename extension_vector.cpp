#include "study_session.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

void showRecords(const std::vector<StudySession>& records) {
    for (const StudySession& session : records) {
        session.show();
        std::cout << '\n';
    }
}

void showSummary(const std::vector<StudySession>& records) {
    const int n = static_cast<int>(records.size());
    const int finished = countFinished(records.data(), n);
    std::cout << "记录数：" << n << "，已结束：" << finished
              << " 条，使用中：" << (n - finished)
              << " 条，总费用：" << totalFee(records.data(), n) << " 元\n";
}

}  // namespace

int main() {
    std::cout << "=== 拓展 A：vector<StudySession> ===\n";

    std::vector<StudySession> records;
    records.push_back(
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"));
    records.push_back(
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"));
    records.push_back(
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming"));

    // 先通过指针对前三条中的已完成记录结算。
    StudySession* p101 = findById(records.data(), 3, 101);
    if (p101 != nullptr) {
        p101->finish(Time(9, 5));
    }
    StudySession* p202 = findById(records.data(), 3, 202);
    if (p202 != nullptr) {
        p202->finish(Time(10, 31));
    }

    std::cout << "\n--- push_back 加入第 4 条记录之前 ---\n";
    showRecords(records);
    showSummary(records);

    // push_back 可能会移动原有元素，因此之前取得的数组元素指针不能继续使用。
    records.push_back(
        StudySession(404, SeatType::Quiet, Time(12, 40), "王同学"));

    std::cout << "\n--- push_back 加入第 4 条记录之后 ---\n";
    showRecords(records);
    showSummary(records);

    // 新增完成后再查找并取得元素地址，随后通过该地址结算。
    const int n = static_cast<int>(records.size());
    StudySession* p404 = findById(records.data(), n, 404);
    if (p404 != nullptr) {
        p404->finish(Time(13, 45));
    }

    std::cout << "\nfindById(records, 4, 404) 返回 "
              << static_cast<const void*>(p404)
              << "；&records[3] = "
              << static_cast<const void*>(&records[3])
              << "；地址相同：" << (p404 == &records[3] ? "是" : "否")
              << '\n';
    std::cout << "404 号记录："
              << (records[3].isFinished() ? "已结束" : "使用中")
              << "，" << records[3].durationMinutes() << " 分钟，"
              << records[3].feeYuan() << " 元\n";

    std::cout << "\n--- 通过第 4 条记录的地址结算之后 ---\n";
    showRecords(records);
    showSummary(records);

    const bool ok =
        records.size() == 4 && records[3].getId() == 404 &&
        p404 == &records[3] && records[3].isFinished() &&
        records[3].durationMinutes() == 65 && records[3].feeYuan() == 9 &&
        countFinished(records.data(), n) == 3 &&
        totalFee(records.data(), n) == 25;

    std::cout << "\n拓展 A 自检：" << (ok ? "通过" : "未通过") << '\n';
    return ok ? 0 : 1;
}
