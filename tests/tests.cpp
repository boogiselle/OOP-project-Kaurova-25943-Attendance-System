#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <cstdio>
#include <fstream>
#include <iterator>
#include "student.h"
#include "lesson.h"
#include "lesson_group.h"
#include "attendance_record.h"
#include "attendance_manager.h"
#include "report_generator.h"
#include "file_attendance_repository.h"

TEST(StudentTest, CreatesStudentCorrectly) // test student creation with correct data
{
    attendance::Student student(1, "Catherine", "Pierce", "ABCD-812-127", "IIR", 2);

    EXPECT_EQ(student.getID(), 1);
    EXPECT_EQ(student.getFirstName(), "Catherine");
    EXPECT_EQ(student.getLastName(), "Pierce");
    EXPECT_EQ(student.getGroup(), "ABCD-812-127");
    EXPECT_EQ(student.getFaculty(), "IIR");
    EXPECT_EQ(student.getCourse(), 2);
}

TEST(StudentTest, RejectsInvalidID) // test that student with invalid ID can't be created
{
    EXPECT_THROW(
        attendance::Student(0, "Catherine", "Pierce", "ABCD-812-127", "IIR", 2),
        std::invalid_argument
    );
}

TEST(StudentTest, RejectsEmptyFirstName) // test that student with empty first name can't be created
{
    EXPECT_THROW(
        attendance::Student(1, "", "Pierce", "ABCD-812-127", "IIR", 2),
        std::invalid_argument
    );
}

TEST(StudentTest, RejectsInvalidCourse) // test that student with invalid course can't be created
{
    EXPECT_THROW(
        attendance::Student(1, "Catherine", "Pierce", "ABCD-812-127", "IIR", 0),
        std::invalid_argument
    );
}

TEST(LessonTest, CreatesLessonCorrectly) // test lesson creation with correct data
{
    attendance::Lesson lesson(
        143,
        "OOP",
        "01.09.2026",
        "10:00",
        attendance::LessonType::Lecture
    );

    EXPECT_EQ(lesson.getID(), 143);
    EXPECT_EQ(lesson.getSubject(), "OOP");
    EXPECT_EQ(lesson.getDate(), "01.09.2026");
    EXPECT_EQ(lesson.getTime(), "10:00");
    EXPECT_EQ(lesson.getType(), attendance::LessonType::Lecture);
}

TEST(LessonTest, RejectsInvalidID) // test that lesson with invalid ID can't be created
{
    EXPECT_THROW(
        attendance::Lesson(
            0, "OOP", "01.09.2026", "10:00",
            attendance::LessonType::Lecture
        ),
        std::invalid_argument
    );
}

TEST(LessonTest, RejectsEmptySubject) // test that lesson with empty subject can't be created
{
    EXPECT_THROW(
        attendance::Lesson(
            143, "", "01.09.2026", "10:00",
            attendance::LessonType::Lecture
        ),
        std::invalid_argument
    );
}

TEST(LessonTest, RejectsEmptyDate) // test that lesson with empty date can't be created
{
    EXPECT_THROW(
        attendance::Lesson(
            143, "OOP", "", "10:00",
            attendance::LessonType::Lecture
        ),
        std::invalid_argument
    );
}

TEST(LessonTest, RejectsEmptyTime) // test that lesson with empty time can't be created
{
    EXPECT_THROW(
        attendance::Lesson(
            143, "OOP", "01.09.2026", "",
            attendance::LessonType::Lecture
        ),
        std::invalid_argument
    );
}

TEST(LessonGroupTest, CreatesLessonGroupCorrectly) // test lesson group creation with correct data
{
    attendance::LessonGroup lessonGroup(143, "ABCD-812-127");

    EXPECT_EQ(lessonGroup.getLessonID(), 143);
    EXPECT_EQ(lessonGroup.getGroup(), "ABCD-812-127");
}

TEST(LessonGroupTest, RejectsInvalidLessonID) // test that lesson group with invalid lesson ID can't be created
{
    EXPECT_THROW(
        attendance::LessonGroup(0, "ABCD-812-127"),
        std::invalid_argument
    );
}

TEST(LessonGroupTest, RejectsEmptyGroup) // test that lesson group with empty group name can't be created
{
    EXPECT_THROW(
        attendance::LessonGroup(143, ""),
        std::invalid_argument
    );
}

TEST(AttendanceRecordTest, CreatesRecordCorrectly) // test attendance record creation with correct data
{
    attendance::AttendanceRecord record(
        1, 1, 143, attendance::AttendanceStatus::Present
    );

    EXPECT_EQ(record.getID(), 1);
    EXPECT_EQ(record.getStudentID(), 1);
    EXPECT_EQ(record.getLessonID(), 143);
    EXPECT_EQ(record.getStatus(), attendance::AttendanceStatus::Present);
}

TEST(AttendanceRecordTest, RejectsInvalidID) // test that attendance record with invalid ID can't be created
{
    EXPECT_THROW(
        attendance::AttendanceRecord(
            0, 1, 143, attendance::AttendanceStatus::Present
        ),
        std::invalid_argument
    );
}

TEST(AttendanceRecordTest, RejectsInvalidStudentID) // test that record with invalid student ID can't be created
{
    EXPECT_THROW(
        attendance::AttendanceRecord(
            1, 0, 143, attendance::AttendanceStatus::Present
        ),
        std::invalid_argument
    );
}

TEST(AttendanceRecordTest, RejectsInvalidLessonID) // test that record with invalid lesson ID can't be created
{
    EXPECT_THROW(
        attendance::AttendanceRecord(
            1, 1, 0, attendance::AttendanceStatus::Present
        ),
        std::invalid_argument
    );
}

// test fixture with prepared student, lesson and group
class AttendanceManagerTest : public testing::Test
{
protected:
    attendance::AttendanceManager manager;

    attendance::Student student{
        1, "Catherine", "Pierce", "ABCD-812-127", "IIR", 2
    };

    attendance::Lesson lesson{
        143, "OOP", "01.09.2026", "10:00",
        attendance::LessonType::Lecture
    };

    // add test data before each test
    void SetUp() override
    {
        manager.addStudent(student);
        manager.addLesson(lesson);
        manager.addLessonGroup(
            attendance::LessonGroup(143, "ABCD-812-127")
        );
    }
};

TEST_F(AttendanceManagerTest, AddsStudentCorrectly) // test adding a student to the manager
{
    EXPECT_EQ(manager.getStudents().size(), 1);
    EXPECT_EQ(manager.getStudents()[0].getID(), 1);
}

TEST_F(AttendanceManagerTest, RejectsDuplicateStudent) // test that duplicate students can't be added
{
    EXPECT_THROW(
        manager.addStudent(student),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, AddsLessonCorrectly) // test adding a lesson to the manager
{
    EXPECT_EQ(manager.getLessons().size(), 1);
    EXPECT_EQ(manager.getLessons()[0].getID(), 143);
}

TEST_F(AttendanceManagerTest, RejectsDuplicateLesson) // test that duplicate lessons can't be added
{
    EXPECT_THROW(
        manager.addLesson(lesson),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, AddsLessonGroupCorrectly) // test assigning a group to a lesson
{
    EXPECT_EQ(manager.getLessonGroups().size(), 1);
    EXPECT_EQ(manager.getLessonGroups()[0].getGroup(), "ABCD-812-127");
}

TEST_F(AttendanceManagerTest, RejectsGroupForNonexistentLesson) // test that a group can't be assigned to a lesson that does not exist
{
    EXPECT_THROW(
        manager.addLessonGroup(
            attendance::LessonGroup(999, "ABCD-812-127")
        ),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, AddsAttendanceRecordCorrectly) // test adding an attendance record
{
    attendance::AttendanceRecord record(
        1, 1, 143, attendance::AttendanceStatus::Present
    );

    manager.addAttendanceRecord(record);

    EXPECT_EQ(manager.getAttendanceRecords().size(), 1);
    EXPECT_EQ(
        manager.getAttendanceRecords()[0].getStatus(),
        attendance::AttendanceStatus::Present
    );
}

TEST_F(AttendanceManagerTest, RejectsRecordForNonexistentStudent) // test that attendance can't be recorded for a nonexistent student
{
    EXPECT_THROW(
        manager.addAttendanceRecord(
            attendance::AttendanceRecord(
                1, 999, 143, attendance::AttendanceStatus::Present
            )
        ),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, RejectsRecordForNonexistentLesson) // test that attendance can't be recorded for a nonexistent lesson
{
    EXPECT_THROW(
        manager.addAttendanceRecord(
            attendance::AttendanceRecord(
                1, 1, 999, attendance::AttendanceStatus::Present
            )
        ),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, RejectsRecordForUnassignedGroup) // test that attendance can't be recorded for an unassigned group
{
    manager.addStudent(
        attendance::Student(
            2, "Elena", "Gilbert", "FEAR-781-50", "IIR", 2
        )
    );

    EXPECT_THROW(
        manager.addAttendanceRecord(
            attendance::AttendanceRecord(
                2, 2, 143, attendance::AttendanceStatus::Present
            )
        ),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, RejectsDuplicateAttendanceRecord) // test that duplicate attendance records can't be added
{
    attendance::AttendanceRecord record(
        1, 1, 143, attendance::AttendanceStatus::Present
    );

    manager.addAttendanceRecord(record);

    EXPECT_THROW(
        manager.addAttendanceRecord(
            attendance::AttendanceRecord(
                2, 1, 143, attendance::AttendanceStatus::Absent
            )
        ),
        std::invalid_argument
    );
}

TEST_F(AttendanceManagerTest, GeneratesStudentReportCorrectly) // test generating a student report with correct data
{
    manager.addAttendanceRecord(
        attendance::AttendanceRecord(
            1, 1, 143, attendance::AttendanceStatus::Present
        )
    );

    std::string report =
        attendance::ReportGenerator::generateStudentReport(manager, 1);

    EXPECT_NE(report.find("Catherine Pierce"), std::string::npos);
    EXPECT_NE(report.find("ABCD-812-127"), std::string::npos);
    EXPECT_NE(report.find("OOP"), std::string::npos);
    EXPECT_NE(report.find("Present"), std::string::npos);
    EXPECT_NE(report.find("Attendance: 100"), std::string::npos);
}

TEST_F(AttendanceManagerTest, GeneratesReportWithAbsentLessons) // test generating a report with absent lessons
{
    manager.addAttendanceRecord(
        attendance::AttendanceRecord(
            1, 1, 143, attendance::AttendanceStatus::Absent
        )
    );

    std::string report =
        attendance::ReportGenerator::generateStudentReport(manager, 1);

    EXPECT_NE(report.find("Absent"), std::string::npos);
    EXPECT_NE(report.find("Attendance: 0"), std::string::npos);
}

TEST_F(AttendanceManagerTest, RejectsReportForNonexistentStudent) // test that a report can't be generated for a nonexistent student
{
    EXPECT_THROW(
        attendance::ReportGenerator::generateStudentReport(manager, 999),
        std::invalid_argument
    );
}

TEST(FileAttendanceRepositoryTest, SavesDataCorrectly) // test saving attendance data to a file
{
    attendance::AttendanceManager manager;

    manager.addStudent(
        attendance::Student(
            777, "Damon", "Salvatore",
            "ABCD-812-127", "IIR", 1
        )
    );

    manager.addLesson(
        attendance::Lesson(
            28, "Maths", "15.12.2018", "14:30",
            attendance::LessonType::Lecture
        )
    );

    manager.addLessonGroup(
        attendance::LessonGroup(28, "ABCD-812-127")
    );

    manager.addAttendanceRecord(
        attendance::AttendanceRecord(
            6, 777, 28,
            attendance::AttendanceStatus::Present
        )
    );

    attendance::FileAttendanceRepository repository;
    const std::string filename = "test_data.txt";

    repository.save(manager, filename);

    std::ifstream file(filename);
    ASSERT_TRUE(file.is_open());

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    EXPECT_NE(content.find("Damon"), std::string::npos);
    EXPECT_NE(content.find("Maths"), std::string::npos);
    EXPECT_NE(content.find("ABCD-812-127"), std::string::npos);

    file.close();
    // remove the temporary test file
    std::remove(filename.c_str());
}

TEST(FileAttendanceRepositoryTest, LoadsDataCorrectly) // test loading attendance data from a file
{
    attendance::AttendanceManager original;

    original.addStudent(
        attendance::Student(
            777, "Damon", "Salvatore",
            "ABCD-812-127", "IIR", 1
        )
    );

    original.addLesson(
        attendance::Lesson(
            28, "Maths", "15.12.2018", "14:30",
            attendance::LessonType::Lecture
        )
    );

    original.addLessonGroup(
        attendance::LessonGroup(28, "ABCD-812-127")
    );

    original.addAttendanceRecord(
        attendance::AttendanceRecord(
            6, 777, 28,
            attendance::AttendanceStatus::Present
        )
    );

    attendance::FileAttendanceRepository repository;
    const std::string filename = "test_data.txt";

    repository.save(original, filename);

    attendance::AttendanceManager loaded;

    EXPECT_TRUE(repository.load(loaded, filename));

    EXPECT_EQ(loaded.getStudents().size(), 1);
    EXPECT_EQ(loaded.getLessons().size(), 1);
    EXPECT_EQ(loaded.getLessonGroups().size(), 1);
    EXPECT_EQ(loaded.getAttendanceRecords().size(), 1);

    EXPECT_EQ(loaded.getStudents()[0].getFirstName(), "Damon");
    EXPECT_EQ(loaded.getLessons()[0].getSubject(), "Maths");

    EXPECT_EQ(
        loaded.getAttendanceRecords()[0].getStatus(),
        attendance::AttendanceStatus::Present
    );

    // remove the temporary test file
    std::remove(filename.c_str());
}