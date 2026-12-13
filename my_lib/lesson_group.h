#pragma once
#include <string>

namespace attendance
{
    /**
     * @brief connects a lesson with a student group
     */
    class LessonGroup
    {
    private:
        int lessonID;
        std::string group;

    public:
        /**
         * @brief creates a lesson group assignment
         */
        LessonGroup(int lessonID, const std::string& group);

        int getLessonID() const;
        std::string getGroup() const;

        void setGroup(const std::string& group);
    };
}