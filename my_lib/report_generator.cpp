#include "report_generator.h"
#include <sstream>
#include <stdexcept>

namespace attendance
{
    std::string ReportGenerator::generateStudentReport(
        const AttendanceManager& manager,
        int studentID
    )
    {
        // find the student by ID
        const Student* student = nullptr;

        for (const Student& current : manager.getStudents())
        {
            if (current.getID() == studentID)
            {
                student = &current;
                break;
            }
        }

        if (student == nullptr) // check if student exists
            throw std::invalid_argument("student doesn't exist");

        // create the report
        std::ostringstream report;

        report << "Attendance report\n";
        report << "Student: " << student->getFirstName()
            << " " << student->getLastName() << "\n";
        report << "Group: " << student->getGroup() << "\n\n";

        // count all lessons and attendance statuses
        int total = 0;
        int present = 0;
        int absent = 0;

        // find attendance records for the selected student
        for (const AttendanceRecord& record : manager.getAttendanceRecords())
        {
            if (record.getStudentID() != studentID)
                continue;

            //find the lesson for the attendance record
            const Lesson* lesson = nullptr;

            for (const Lesson& current : manager.getLessons())
            {
                if (current.getID() == record.getLessonID())
                {
                    lesson = &current;
                    break;
                }
            }

            if (lesson == nullptr)
                continue;

            report << lesson->getDate() << " | "
                << lesson->getSubject() << " | ";

            if (record.getStatus() == AttendanceStatus::Present)
            {
                report << "Present\n";
                present++;
            }
            else
            {
                report << "Absent\n";
                absent++;
            }

            total++;
        }

        report << "\nTotal lessons: " << total << "\n";
        report << "Present: " << present << "\n";
        report << "Absent: " << absent << "\n";

        double percentage = 0.0;

        // calculate attendance percentage
        if (total > 0)
            percentage = static_cast<double>(present) / total * 100.0;

        report << "Attendance: " << percentage << "%\n";

        return report.str();
    }
}
