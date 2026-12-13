#include "file_attendance_repository.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>

namespace attendance
{
    // polymorphic implementation of the save method
    void FileAttendanceRepository::save(
        const AttendanceManager& manager,
        const std::string& filename
    )
    {
        std::ofstream file(filename);

        if (!file.is_open())
            throw std::runtime_error("couldn't open file for saving");

        file << "STUDENTS\n";
        file << manager.getStudents().size() << "\n";

        for (const Student& student : manager.getStudents())
        {
            file << student.getID() << " "
                << std::quoted(student.getFirstName()) << " "
                << std::quoted(student.getLastName()) << " "
                << std::quoted(student.getGroup()) << " "
                << std::quoted(student.getFaculty()) << " "
                << student.getCourse() << "\n";
        }

        file << "LESSONS\n";
        file << manager.getLessons().size() << "\n";

        for (const Lesson& lesson : manager.getLessons())
        {
            file << lesson.getID() << " "
                << std::quoted(lesson.getSubject()) << " "
                << std::quoted(lesson.getDate()) << " "
                << std::quoted(lesson.getTime()) << " "
                << static_cast<int>(lesson.getType()) << "\n";
        }

        file << "LESSON GROUPS\n";
        file << manager.getLessonGroups().size() << "\n";

        for (const LessonGroup& lessonGroup : manager.getLessonGroups())
        {
            file << lessonGroup.getLessonID() << " "
                << std::quoted(lessonGroup.getGroup()) << "\n";
        }

        file << "ATTENDANCE RECORDS\n";
        file << manager.getAttendanceRecords().size() << "\n";

        for (const AttendanceRecord& record : manager.getAttendanceRecords())
        {
            file << record.getID() << " "
                << record.getStudentID() << " "
                << record.getLessonID() << " "
                << static_cast<int>(record.getStatus()) << "\n";
        }

        if (!file.good())
            throw std::runtime_error("couldn't write data file");
    }

    // polymorphic implementation of the load method
    bool FileAttendanceRepository::load(
        AttendanceManager& manager,
        const std::string& filename
    )
    {
        std::ifstream file(filename);

        if (!file.is_open())
            return false;

        std::string section;
        int count;

        // load students
        if (!std::getline(file >> std::ws, section) ||
            section != "STUDENTS")
            throw std::runtime_error("invalid students section");

        if (!(file >> count) || count < 0)
            throw std::runtime_error("invalid students count");

        for (int i = 0; i < count; i++)
        {
            int id;
            int course;
            std::string firstName;
            std::string lastName;
            std::string group;
            std::string faculty;

            if (!(file >> id
                >> std::quoted(firstName)
                >> std::quoted(lastName)
                >> std::quoted(group)
                >> std::quoted(faculty)
                >> course))
                throw std::runtime_error("invalid student data");

            manager.addStudent(
                Student(id, firstName, lastName, group, faculty, course)
            );
        }

        // load lessons
        if (!std::getline(file >> std::ws, section) ||
            section != "LESSONS")
            throw std::runtime_error("invalid lessons section");

        if (!(file >> count) || count < 0)
            throw std::runtime_error("invalid lessons count");

        for (int i = 0; i < count; i++)
        {
            int id;
            int type;
            std::string subject;
            std::string date;
            std::string time;

            if (!(file >> id
                >> std::quoted(subject)
                >> std::quoted(date)
                >> std::quoted(time)
                >> type))
                throw std::runtime_error("invalid lesson data");

            if (type < 0 || type > 1)
                throw std::runtime_error("invalid lesson type");

            manager.addLesson(
                Lesson(
                    id, subject, date, time,
                    static_cast<LessonType>(type)
                )
            );
        }

        // load lesson groups
        if (!std::getline(file >> std::ws, section) ||
            section != "LESSON GROUPS")
            throw std::runtime_error("invalid lesson groups section");

        if (!(file >> count) || count < 0)
            throw std::runtime_error("invalid lesson groups count");

        for (int i = 0; i < count; i++)
        {
            int lessonID;
            std::string group;

            if (!(file >> lessonID >> std::quoted(group)))
                throw std::runtime_error("invalid lesson group data");

            manager.addLessonGroup(LessonGroup(lessonID, group));
        }

        // load attendance records
        if (!std::getline(file >> std::ws, section) ||
            section != "ATTENDANCE RECORDS")
            throw std::runtime_error("invalid attendance records section");

        if (!(file >> count) || count < 0)
            throw std::runtime_error("invalid attendance records count");

        for (int i = 0; i < count; i++)
        {
            int id;
            int studentID;
            int lessonID;
            int status;

            if (!(file >> id >> studentID >> lessonID >> status))
                throw std::runtime_error("invalid attendance record data");

            if (status < 0 || status > 1)
                throw std::runtime_error("invalid attendance status");

            manager.addAttendanceRecord(
                AttendanceRecord(
                    id, studentID, lessonID,
                    static_cast<AttendanceStatus>(status)
                )
            );
        }

        return true;
    }
}

