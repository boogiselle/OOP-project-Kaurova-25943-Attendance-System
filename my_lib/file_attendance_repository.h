#pragma once
#include "attendance_repository.h"

namespace attendance
{
    /**
     * @brief saves and loads attendance data from a file
     */
     // inheritance: FileAttendanceRepository inherits from AttendanceRepository
    class FileAttendanceRepository : public AttendanceRepository
    {
    public:
        /**
         * @brief saves all attendance data to a file
         * @param manager attendance data
         * @param filename file name
         */
        void save(
            const AttendanceManager& manager,
            const std::string& filename
        ) override;

        /**
         * @brief loads attendance data from a file
         * @param manager attendance data
         * @param filename file name
         * @return true if data was loaded successfully
         */
        bool load(
            AttendanceManager& manager,
            const std::string& filename
        ) override;
    };
}