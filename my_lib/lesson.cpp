#include "lesson.h"
#include <stdexcept>

namespace attendance {
    Lesson::Lesson(int id, const std::string& subject, const std::string& date, const std::string& time, LessonType type)
        : id(id), subject(subject), date(date), time(time), type(type)
    {
        // validation of ID and subject
        if (id <= 0) throw std::invalid_argument("id must be positive");
        if (subject.empty()) throw std::invalid_argument("subject can't be empty");

        setDate(date);
        setTime(time);
    }

    int Lesson::getID() const { return id; }
    std::string Lesson::getSubject() const { return subject; }
    std::string Lesson::getDate() const { return date; }
    std::string Lesson::getTime() const { return time; }
    LessonType Lesson::getType() const { return type; }

    void Lesson::setSubject(const std::string& subject)
    {
        if (subject.empty()) throw std::invalid_argument("subject can't be empty");
        this->subject = subject;
    }

    void Lesson::setDate(const std::string& date)
    {
        if (date.length() != 10 || date[2] != '.' || date[5] != '.') // validation of date format
            throw std::invalid_argument("date must have format dd.mm.yyyy");

        for (int i = 0; i < 10; i++)
        {
            if (i == 2 || i == 5) continue;

            if (date[i] < '0' || date[i] > '9')
                throw std::invalid_argument("date must contain only digits and dots");
        }

        int day = (date[0] - '0') * 10 + (date[1] - '0');
        int month = (date[3] - '0') * 10 + (date[4] - '0');

        int year = 0;
        for (int i = 6; i < 10; i++)
        {
            year = year * 10 + (date[i] - '0');
        }

        if (year < 1 || month < 1 || month > 12)
            throw std::invalid_argument("invalid date");

        int daysInMonth[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        bool leapYear = (year % 400 == 0) || 
            (year % 4 == 0 && year % 100 != 0);

        if (month == 2 && leapYear)
            daysInMonth[1] = 29;

        if (day < 1 || day > daysInMonth[month - 1])
            throw std::invalid_argument("invalid date");

        this->date = date;
    }

    void Lesson::setTime(const std::string& time)
    {
        if (time.length() != 5 || time[2] != ':') // validation of time format
            throw std::invalid_argument("time must have format hh:mm");

        if (time[0] < '0' || time[0] > '9' ||
            time[1] < '0' || time[1] > '9' ||
            time[3] < '0' || time[3] > '9' ||
            time[4] < '0' || time[4] > '9')
        {
            throw std::invalid_argument("time must contain only digits and colon");
        }

        int hours = (time[0] - '0') * 10 + (time[1] - '0');
        int minutes = (time[3] - '0') * 10 + (time[4] - '0');

        if (hours > 23 || minutes > 59)
            throw std::invalid_argument("invalid time");

        this->time = time;
    }

    void Lesson::setType(LessonType type)
    {
        this->type = type;
    }
}
