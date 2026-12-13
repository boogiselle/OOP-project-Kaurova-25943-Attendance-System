#pragma once

namespace attendance
{
    /**
     * @brief possible attendance statuses
     */
    enum class AttendanceStatus
    {
        Present,
        Absent
    };

    /**
     * @brief stores a student's attendance record
     */
    class AttendanceRecord
    {
    private:
        int id;
        int studentID;
        int lessonID;
        AttendanceStatus status;

    public:
        /**
         * @brief creates an attendance record
         */
        AttendanceRecord(int id, int studentID, int lessonID, AttendanceStatus status);

        int getID() const;
        int getStudentID() const;
        int getLessonID() const;
        AttendanceStatus getStatus() const;

        void setStatus(AttendanceStatus status);
    };
}