#include "attendance_record.h"
#include <stdexcept>

namespace attendance {
    AttendanceRecord::AttendanceRecord(int id, int studentID, int lessonID, AttendanceStatus status)
        :id(id), studentID(studentID), lessonID(lessonID), status(status)
    {
        // validate attendance record data
        if (id <= 0) throw std::invalid_argument("ID must be positive");
        if (studentID <= 0) throw std::invalid_argument("student ID must be positive");
        if (lessonID <= 0) throw std::invalid_argument("lesson ID must be positive");
    }

    int AttendanceRecord::getID() const { return id; }
    int AttendanceRecord::getStudentID() const { return studentID; }
    int AttendanceRecord::getLessonID() const { return lessonID; }
    AttendanceStatus AttendanceRecord::getStatus() const { return status; }

    void AttendanceRecord::setStatus(AttendanceStatus status)
    {
        this->status = status;
    }
}