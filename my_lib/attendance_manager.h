#pragma once
#include <vector>
#include "student.h"
#include "lesson.h"
#include "lesson_group.h"
#include "attendance_record.h"

namespace attendance
{
    /**
     * @brief manages students, lessons and attendance records
     */
    class AttendanceManager
    {
    private:
        std::vector<Student> students;
        std::vector<Lesson> lessons;
        std::vector<LessonGroup> lessonGroups;
        std::vector<AttendanceRecord> attendanceRecords;

    public:
        /**
         * @brief adds a student to the system
         */
        void addStudent(const Student& student);

        /**
         * @brief adds a lesson to the system
         */
        void addLesson(const Lesson& lesson);

        /**
         * @brief assigns a group to a lesson
         */
        void addLessonGroup(const LessonGroup& lessonGroup);

        /**
         * @brief adds an attendance record
         */
        void addAttendanceRecord(const AttendanceRecord& record);

        const std::vector<Student>& getStudents() const;
        const std::vector<Lesson>& getLessons() const;
        const std::vector<LessonGroup>& getLessonGroups() const;
        const std::vector<AttendanceRecord>& getAttendanceRecords() const;
    };
}