#include "study_session.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct TestChecker {
    int number = 0;
    std::string title;
    std::vector<std::string> failures;
    int passed = 0;
    int failed = 0;

    void begin(int testNumber, const std::string& testTitle) {
        number = testNumber;
        title = testTitle;
        failures.clear();
    }

    void expect(bool condition, const std::string& detail) {
        if (!condition) {
            failures.push_back(detail);
        }
    }

    void end() {
        if (failures.empty()) {
            std::cout << "测试 " << number << "  " << title << " ... 通过\n";
            ++passed;
            return;
        }

        std::cout << "测试 " << number << "  " << title << " ... 失败\n";
        for (const std::string& failure : failures) {
            std::cout << "    - " << failure << '\n';
        }
        ++failed;
    }
};

void runDemo() {
    std::cout << "=== 自习室计费单 · 第六章演示 ===\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    // 先查到记录地址，再通过指针完成结算。
    StudySession* p101 = findById(records, 3, 101);
    if (p101 != nullptr) {
        p101->finish(Time(9, 5));
    }
    StudySession* p202 = findById(records, 3, 202);
    if (p202 != nullptr) {
        p202->finish(Time(10, 31));
    }

    std::cout << "findById(records, 3, 101) 返回 "
              << static_cast<const void*>(p101)
              << "；&records[0] = "
              << static_cast<const void*>(&records[0])
              << "；地址相同："
              << (p101 == &records[0] ? "是" : "否") << '\n';

    for (int i = 0; i < 3; ++i) {
        records[i].show();
        std::cout << '\n';
    }

    const int finished = countFinished(records, 3);
    std::cout << "已结束：" << finished << " 条，使用中：" << (3 - finished)
              << " 条，总费用：" << totalFee(records, 3) << " 元\n";
}

bool runRequiredTests() {
    TestChecker checker;

    // 1. 默认 Time；Time(8,10)。
    checker.begin(1, "Time 默认构造与 Time(8,10)");
    {
        Time defaultTime;
        Time morning(8, 10);
        std::ostringstream defaultOut;
        std::ostringstream morningOut;
        defaultTime.show(defaultOut);
        morning.show(morningOut);

        checker.expect(defaultOut.str() == "00:00", "默认 Time 应显示 00:00");
        checker.expect(defaultTime.minutesSinceMidnight() == 0,
                       "默认 Time 应为 0 分钟");
        checker.expect(morningOut.str() == "08:10", "Time(8,10) 应显示 08:10");
        checker.expect(morning.minutesSinceMidnight() == 490,
                       "Time(8,10) 应为 490 分钟");
    }
    checker.end();

    // 2. 新记录尚未结束。
    checker.begin(2, "新记录尚未结束");
    {
        StudySession session(101, SeatType::Standard, Time(8, 10), "张同学");
        checker.expect(!session.isFinished(), "新记录不应已结束");
        checker.expect(session.durationMinutes() == 0, "新记录时长应为 0");
        checker.expect(session.feeYuan() == 0, "新记录费用应为 0");
    }
    checker.end();

    // 3. 标准座 55 分钟；安静座 91 分钟。
    checker.begin(3, "标准座 55 分钟；安静座 91 分钟");
    {
        StudySession standard(101, SeatType::Standard, Time(8, 10), "张同学");
        checker.expect(standard.finish(Time(9, 5)), "标准座应能结算");
        checker.expect(standard.durationMinutes() == 55, "标准座应为 55 分钟");
        checker.expect(standard.feeYuan() == 4, "标准座 55 分钟应为 4 元");

        StudySession quiet(202, SeatType::Quiet, Time(9, 0), "李同学");
        checker.expect(quiet.finish(Time(10, 31)), "安静座应能结算");
        checker.expect(quiet.durationMinutes() == 91, "安静座应为 91 分钟");
        checker.expect(quiet.feeYuan() == 12, "安静座 91 分钟应为 12 元");
    }
    checker.end();

    // 4. 标准座 30 分钟；31 分钟。
    checker.begin(4, "标准座 30 分钟；31 分钟");
    {
        StudySession halfHour(1, SeatType::Standard, Time(8, 10), "A");
        checker.expect(halfHour.finish(Time(8, 40)), "30 分钟记录应能结算");
        checker.expect(halfHour.durationMinutes() == 30, "应为 30 分钟");
        checker.expect(halfHour.feeYuan() == 2, "标准座 30 分钟应为 2 元");

        StudySession overHalfHour(2, SeatType::Standard, Time(8, 10), "B");
        checker.expect(overHalfHour.finish(Time(8, 41)),
                       "31 分钟记录应能结算");
        checker.expect(overHalfHour.durationMinutes() == 31, "应为 31 分钟");
        checker.expect(overHalfHour.feeYuan() == 4,
                       "标准座 31 分钟应不足 30 分钟按一段，共 4 元");
    }
    checker.end();

    // 5. 结束时间等于或早于开始；再给合法时间。
    checker.begin(5, "结束时间等于或早于开始；再给合法时间");
    {
        StudySession session(101, SeatType::Standard, Time(8, 10), "张同学");
        checker.expect(!session.finish(Time(8, 10)), "结束时间等于开始应返回 false");
        checker.expect(!session.finish(Time(8, 5)), "结束时间早于开始应返回 false");
        checker.expect(!session.isFinished(), "非法结算后应仍为使用中");
        checker.expect(session.durationMinutes() == 0 && session.feeYuan() == 0,
                       "非法结算后时长和费用应仍为 0");
        checker.expect(session.finish(Time(8, 40)), "合法结束时间应返回 true");
        checker.expect(session.isFinished(), "合法结算后应为已结束");
        checker.expect(session.durationMinutes() == 30 && session.feeYuan() == 2,
                       "合法结算后应为 30 分钟、2 元");
    }
    checker.end();

    // 6. 再次结束已完成的记录。
    checker.begin(6, "再次结束已完成的记录");
    {
        StudySession session(101, SeatType::Standard, Time(8, 10), "张同学");
        checker.expect(session.finish(Time(9, 5)), "第一次合法结算应成功");
        const int originalFee = session.feeYuan();
        const int originalEnd = session.getEndTime().minutesSinceMidnight();
        checker.expect(!session.finish(Time(10, 30)),
                       "再次结算应返回 false");
        checker.expect(session.feeYuan() == originalFee, "原费用应保持不变");
        checker.expect(session.getEndTime().minutesSinceMidnight() == originalEnd,
                       "原结束时间应保持不变");
        checker.expect(originalFee == 4 && originalEnd == 9 * 60 + 5,
                       "原费用和结束时间应为 4 元、09:05");
    }
    checker.end();

    // 7. 查找数组首、末、缺失编号。
    checker.begin(7, "查找数组首、末、缺失编号");
    {
        StudySession records[3] = {
            StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
            StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
            StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
        };
        checker.expect(findById(records, 3, 101) == &records[0],
                       "查找 101 应返回 &records[0]");
        checker.expect(findById(records, 3, 303) == &records[2],
                       "查找 303 应返回 &records[2]");
        checker.expect(findById(records, 3, 999) == nullptr,
                       "查找 999 应返回 nullptr");
    }
    checker.end();

    // 8. 通过 101 号记录的指针结算。
    checker.begin(8, "通过 101 号记录的指针结算");
    {
        StudySession records[3] = {
            StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
            StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
            StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
        };
        StudySession* p = findById(records, 3, 101);
        checker.expect(p == &records[0], "p 应指向 records[0]");
        if (p != nullptr) {
            checker.expect(p->finish(Time(9, 5)), "通过 p 结算应成功");
        }
        checker.expect(records[0].isFinished(), "records[0] 应变为已结束");
        checker.expect(records[0].durationMinutes() == 55 &&
                           records[0].feeYuan() == 4,
                       "records[0] 应为 55 分钟、4 元");
        checker.expect(!records[1].isFinished() && !records[2].isFinished(),
                       "其余记录不应被结算");
        checker.expect(records[1].durationMinutes() == 0 &&
                           records[2].durationMinutes() == 0,
                       "其余记录时长应保持不变");
    }
    checker.end();

    // 9. 按第 2 页数据汇总；n 为 0。
    checker.begin(9, "按演示数据汇总；n 为 0");
    {
        StudySession records[3] = {
            StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
            StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
            StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
        };
        records[0].finish(Time(9, 5));
        records[1].finish(Time(10, 31));

        checker.expect(countFinished(records, 3) == 2, "已结束记录应为 2 条");
        checker.expect(totalFee(records, 3) == 16, "总费用应为 16 元");
        checker.expect(countFinished(records, 0) == 0,
                       "n 为 0 时已结束数量应为 0");
        checker.expect(totalFee(records, 0) == 0,
                       "n 为 0 时总费用应为 0");
    }
    checker.end();

    // 10. backup 是独立副本，且不加入原数组汇总。
    checker.begin(10, "复制未结束的 101 为 backup");
    {
        StudySession records[1] = {
            StudySession(101, SeatType::Standard, Time(8, 10), "张同学")
        };
        StudySession backup = records[0];

        checker.expect(!records[0].isFinished() && !backup.isFinished(),
                       "复制时原记录和 backup 均应未结束");
        checker.expect(records[0].finish(Time(9, 5)),
                       "原记录 55 分钟结算应成功");
        checker.expect(backup.finish(Time(8, 40)),
                       "backup 30 分钟结算应成功");
        checker.expect(records[0].durationMinutes() == 55 &&
                           records[0].feeYuan() == 4,
                       "原记录应为 55 分钟、4 元");
        checker.expect(backup.durationMinutes() == 30 && backup.feeYuan() == 2,
                       "backup 应为 30 分钟、2 元");
        checker.expect(backup.getId() == 101 && backup.getName() == "张同学",
                       "backup 应复制原记录内容");
        checker.expect(countFinished(records, 1) == 1 &&
                           totalFee(records, 1) == 4,
                       "原数组汇总应只包含原记录：1 条、4 元");
    }
    checker.end();

    // 11. 姓名设为 Chen Ming，再读取和显示。
    checker.begin(11, "姓名设为 Chen Ming 并读取、显示");
    {
        StudySession session(303, SeatType::Standard, Time(10, 0), "待填写");
        session.setName("Chen Ming");
        checker.expect(session.getName() == "Chen Ming",
                       "getName 应返回完整姓名 Chen Ming");
        checker.expect(session.getName().size() == 9,
                       "Chen Ming 应包含中间空格，共 9 个字符");

        std::ostringstream shown;
        session.show(shown);
        const std::string display = shown.str();
        checker.expect(display.find("Chen Ming") != std::string::npos,
                       "show 显示结果应包含完整姓名 Chen Ming");
        std::cout << "  显示：" << display << '\n';
    }
    checker.end();

    std::cout << "\n必做测试：" << checker.passed << "/"
              << (checker.passed + checker.failed) << " 通过\n";
    return checker.failed == 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    const bool testsOnly = argc > 1 && std::string(argv[1]) == "--test";

    if (!testsOnly) {
        runDemo();
        std::cout << '\n';
    }

    const bool testsPassed = runRequiredTests();
    return testsPassed ? 0 : 1;
}
