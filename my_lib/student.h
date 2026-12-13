#pragma once
#include <string>

namespace attendance
{
    /**
     * @brief stores basic student info
     */
    class Student
    {
    private:
        int id;
        std::string firstName;
        std::string lastName;
        std::string group;
        std::string faculty;
        int course;

    public:
        /**
         * @brief creates a student
         * @param id student id
         * @param firstName student's first name
         * @param lastName student's last name
         * @param group student's group
         * @param faculty student's faculty
         * @param course student's course
         */
        Student(int id, const std::string& firstName, const std::string& lastName, const std::string& group, const std::string& faculty, int course);

        int getID() const;
        std::string getFirstName() const;
        std::string getLastName() const;
        std::string getGroup() const;
        std::string getFaculty() const;
        int getCourse() const;

        void setFirstName(const std::string& firstName);
        void setLastName(const std::string& lastName);
        void setGroup(const std::string& group);
        void setFaculty(const std::string& faculty);
        void setCourse(int course);
    };
}