#include "attendance_manager.h"
#include <stdexcept>
#include <string>

// validate attendance manager data
namespace attendance {
    void AttendanceManager::addStudent(const Student& student)
    {
        for (const Student& existing : students)
        {
            if (existing.getID() == student.getID()) throw std::invalid_argument("student with this ID already exists");
        }

        students.push_back(student);
    }

    void AttendanceManager::addLesson(const Lesson& lesson)
    {
        for (const Lesson& existing : lessons) {
            if (existing.getID() == lesson.getID()) throw std::invalid_argument("lesson with this ID already exists");
        }

        lessons.push_back(lesson);
    }

    void AttendanceManager::addLessonGroup(const LessonGroup& lessonGroup)
    {
        bool lessonExists = false;

        for (const Lesson& lesson : lessons) {
            if (lesson.getID() == lessonGroup.getLessonID())
            {
                lessonExists = true;
                break;
            }
        }

        if (!lessonExists) throw std::invalid_argument("lesson doesn't exist");

        for (const LessonGroup& existing : lessonGroups) {
            if (existing.getLessonID() == lessonGroup.getLessonID() &&
                existing.getGroup() == lessonGroup.getGroup()) throw std::invalid_argument("this group is already assigned to the lesson");
        }

        lessonGroups.push_back(lessonGroup);
    }

    void AttendanceManager::addAttendanceRecord(const AttendanceRecord& record)
    {
        std::string studentGroup;
        bool studentExists = false;

        for (const Student& existing : students)
        {
            if (existing.getID() == record.getStudentID())
            {
                studentGroup = existing.getGroup();
                studentExists = true;
                break;
            }
        }

        if (!studentExists) throw std::invalid_argument("student ID doesn't exist");

        bool lessonExists = false;

        for (const Lesson& existing : lessons)
        {
            if (existing.getID() == record.getLessonID())
            {
                lessonExists = true;
                break;
            }
        }

        if (!lessonExists) throw std::invalid_argument("lesson doesn't exist");

        bool groupExists = false;

        for (const LessonGroup& existing : lessonGroups)
        {
            if (existing.getLessonID() == record.getLessonID() &&
                existing.getGroup() == studentGroup)
            {
                groupExists = true;
                break;
            }
        }

        if (!groupExists)
            throw std::invalid_argument("student's group isn't assigned to this lesson");

        for (const AttendanceRecord& existing : attendanceRecords)
        {
            if (existing.getStudentID() == record.getStudentID() &&
                existing.getLessonID() == record.getLessonID())
                throw std::invalid_argument("attendance record already exists");
        }

        attendanceRecords.push_back(record);
    }

    const std::vector<Student>& AttendanceManager::getStudents() const { return students; }
    const std::vector<Lesson>& AttendanceManager::getLessons() const { return lessons; }
    const std::vector<LessonGroup>& AttendanceManager::getLessonGroups() const { return lessonGroups; }
    const std::vector<AttendanceRecord>& AttendanceManager::getAttendanceRecords() const { return attendanceRecords; }
}