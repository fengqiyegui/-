#ifndef STUDY_SESSION_H
#define STUDY_SESSION_H

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

// 第四章原有的 Time 类：使用合法的 24 小时制时间。
class Time {
public:
    Time() : hour_(0), minute_(0) {}

    Time(int hour, int minute) : hour_(hour), minute_(minute) {
        if (hour_ < 0 || hour_ > 23 || minute_ < 0 || minute_ > 59) {
            throw std::invalid_argument("Time must be a valid 24-hour clock value");
        }
    }

    int getHour() const { return hour_; }
    int getMinute() const { return minute_; }

    int minutesSinceMidnight() const { return hour_ * 60 + minute_; }
    int toMinutes() const { return minutesSinceMidnight(); }

    bool isBefore(const Time& other) const {
        return minutesSinceMidnight() < other.minutesSinceMidnight();
    }

    void show() const { show(std::cout); }

    void show(std::ostream& out) const {
        out << std::setfill('0') << std::setw(2) << hour_ << ':'
            << std::setw(2) << minute_ << std::setfill(' ');
    }

private:
    int hour_;
    int minute_;
};

enum class SeatType {
    Standard,
    Quiet,
    STANDARD = Standard,
    QUIET = Quiet
};

inline const char* seatTypeName(SeatType type) {
    return type == SeatType::Quiet ? "安静座" : "标准座";
}

inline int pricePerSegment(SeatType type) {
    return type == SeatType::Quiet ? 3 : 2;
}

class StudySession {
public:
    StudySession(int id, SeatType seatType, const Time& startTime,
                 const std::string& name = "")
        : id_(id),
          name_(name),
          seatType_(seatType),
          startTime_(startTime),
          endTime_(startTime),
          finished_(false),
          durationMinutes_(0),
          feeYuan_(0) {}

    int getId() const { return id_; }
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    SeatType getSeatType() const { return seatType_; }
    const Time& getStartTime() const { return startTime_; }
    const Time& getEndTime() const { return endTime_; }

    bool isFinished() const { return finished_; }
    int durationMinutes() const { return durationMinutes_; }
    int feeYuan() const { return feeYuan_; }

    bool finish(const Time& endTime) {
        if (finished_ ||
            endTime.minutesSinceMidnight() <= startTime_.minutesSinceMidnight()) {
            return false;
        }

        endTime_ = endTime;
        durationMinutes_ =
            endTime_.minutesSinceMidnight() - startTime_.minutesSinceMidnight();
        const int segments = (durationMinutes_ + 29) / 30;  // 不足 30 分钟按一段
        feeYuan_ = segments * pricePerSegment(seatType_);
        finished_ = true;
        return true;
    }

    void show() const { show(std::cout); }

    void show(std::ostream& out) const {
        out << '[' << id_ << "] " << name_ << " | "
            << seatTypeName(seatType_) << " | ";
        startTime_.show(out);
        out << '-';
        if (finished_) {
            endTime_.show(out);
        } else {
            out << "使用中";
        }
        out << " | " << durationMinutes_ << "分钟 | " << feeYuan_
            << "元 | " << (finished_ ? "已结束" : "使用中");
    }

private:
    int id_;
    std::string name_;
    SeatType seatType_;
    Time startTime_;
    Time endTime_;
    bool finished_;
    int durationMinutes_;
    int feeYuan_;
};

inline StudySession* findById(StudySession* a, int n, int id) {
    if (a == nullptr || n <= 0) {
        return nullptr;
    }
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

inline int countFinished(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

inline int totalFee(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i].feeYuan();
    }
    return total;
}

#endif  // STUDY_SESSION_H
