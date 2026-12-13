#pragma once
#include <string>

namespace attendance
{
    /**
     * @brief available lesson types
     */
    enum class LessonType
    {
        Lecture,
        Seminar
    };

    /**
     * @brief stores lesson info
     */
    class Lesson
    {
    private:
        int id;
        std::string subject;
        std::string date;
        std::string time;
        LessonType type;

    public:
        /**
         * @brief creates a lesson and checks its data
         */
        Lesson(int id, const std::string& subject, const std::string& date, const std::string& time, LessonType type);

        int getID() const;
        std::string getSubject() const;
        std::string getDate() const;
        std::string getTime() const;
        LessonType getType() const;

        void setSubject(const std::string& subject);
        void setDate(const std::string& date);
        void setTime(const std::string& time);
        void setType(LessonType type);
    };
}