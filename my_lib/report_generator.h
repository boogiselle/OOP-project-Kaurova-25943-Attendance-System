#pragma once
#include <string>
#include "attendance_manager.h"

namespace attendance
{
    /**
     * @brief generates attendance reports
     */
    class ReportGenerator
    {
    public:
        /**
         * @brief creates a report for one student
         * @param manager attendance data
         * @param studentID student id
         * @return student attendance report
         */
        static std::string generateStudentReport(
            const AttendanceManager& manager,
            int studentID
        );
    };
}