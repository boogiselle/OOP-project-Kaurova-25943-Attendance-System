#include <iostream>
#include <string>
#include <stdexcept>
#include <memory>
#include "attendance_manager.h"
#include "report_generator.h"
#include "attendance_repository.h"
#include "file_attendance_repository.h"

using namespace attendance;

// read an integer from the user and check the input
int readInt(const std::string& message)
{
    while (true)
    {
        std::cout << message;

        std::string input;
        std::getline(std::cin, input);

        // try to convert the input string to integer
        try
        {
            size_t pos;
            int value = std::stoi(input, &pos);

            if (pos == input.size())
                return value;
        }
        catch (...)
        {
        }

        std::cout << "invalid number, try again\n";
    }
}

// read a text value from the user
std::string readText(const std::string& message)
{
    std::cout << message;

    std::string value;
    std::getline(std::cin, value);

    return value;
}

// display all registered students
void showStudents(const AttendanceManager& manager)
{
    std::cout << "\n=== students ===\n";

    for (const Student& student : manager.getStudents())
    {
        std::cout << "id: " << student.getID()
            << " | " << student.getFirstName()
            << " " << student.getLastName()
            << " | group: " << student.getGroup()
            << " | faculty: " << student.getFaculty()
            << " | course: " << student.getCourse()
            << "\n";
    }

    std::cout << "================\n";
}

int main()
{
    // create the main object for managing attendance data
    AttendanceManager manager;

    // repository pattern: separates data storage from business logic
    // polymorphism: using the abstract repository interface
    std::unique_ptr<AttendanceRepository> repository =
        std::make_unique<FileAttendanceRepository>();

    try
    {
        if (repository->load(manager, "attendance_data.txt"))
            std::cout << "data loaded successfully\n";
        else
            std::cout << "no saved data found\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "couldn't load data: " << error.what() << "\n";
    }

    bool running = true;

    // main program loop
    while (running)
    {
        std::cout << "\n========== attendance system ==========\n";
        std::cout << "1. add student\n";
        std::cout << "2. add lesson\n";
        std::cout << "3. assign group to lesson\n";
        std::cout << "4. mark attendance\n";
        std::cout << "5. show student report\n";
        std::cout << "6. show all students\n";
        std::cout << "0. exit\n";
        std::cout << "=======================================\n";

        int choice = readInt("choose an option: ");

        try
        {
            // process the selected menu option
            switch (choice)
            {
            case 1:
            {
                int id = readInt("student id: ");
                std::string firstName = readText("first name: ");
                std::string lastName = readText("last name: ");
                std::string group = readText("group: ");
                std::string faculty = readText("faculty: ");
                int course = readInt("course: ");

                manager.addStudent(
                    Student(id, firstName, lastName, group, faculty, course)
                );

                std::cout << "student added successfully\n";
                break;
            }

            case 2:
            {
                int id = readInt("lesson id: ");
                std::string subject = readText("subject: ");
                std::string date = readText("date: ");
                std::string time = readText("time: ");

                std::cout << "1. lecture\n";
                std::cout << "2. seminar\n";

                int type = readInt("lesson type: ");

                LessonType lessonType;

                if (type == 1)
                    lessonType = LessonType::Lecture;
                else if (type == 2)
                    lessonType = LessonType::Seminar;
                else
                    throw std::invalid_argument("invalid lesson type");

                manager.addLesson(
                    Lesson(id, subject, date, time, lessonType)
                );

                std::cout << "lesson added successfully\n";
                break;
            }

            case 3:
            {
                int lessonID = readInt("lesson id: ");
                std::string group = readText("group: ");

                manager.addLessonGroup(
                    LessonGroup(lessonID, group)
                );

                std::cout << "group assigned successfully\n";
                break;
            }

            case 4:
            {
                int recordID = readInt("record id: ");
                int studentID = readInt("student id: ");
                int lessonID = readInt("lesson id: ");

                std::cout << "1. present\n";
                std::cout << "2. absent\n";

                int status = readInt("attendance status: ");

                AttendanceStatus attendanceStatus;

                if (status == 1)
                    attendanceStatus = AttendanceStatus::Present;
                else if (status == 2)
                    attendanceStatus = AttendanceStatus::Absent;
                else
                    throw std::invalid_argument("invalid attendance status");

                manager.addAttendanceRecord(
                    AttendanceRecord(
                        recordID, studentID, lessonID, attendanceStatus
                    )
                );

                std::cout << "attendance recorded successfully\n";
                break;
            }

            case 5:
            {
                int studentID = readInt("student id: ");

                std::cout << "\n"
                    << ReportGenerator::generateStudentReport(
                        manager, studentID
                    );

                break;
            }

            case 6:
            {
                showStudents(manager);
                break;
            }

            case 0:
            {
                try
                {
                    repository->save(manager, "attendance_data.txt");
                    std::cout << "data saved successfully\n";
                }
                catch (const std::exception& error)
                {
                    std::cout << "couldn't save data: " << error.what() << "\n";
                }

                running = false;
                break;
            }

            default:
                std::cout << "unknown option, try again\n";
            }
        }
        // handle errors during menu operations
        catch (const std::exception& error)
        {
            std::cout << "error: " << error.what() << "\n";
        }
    }

    return 0;
}
