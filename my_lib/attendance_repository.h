#pragma once
#include "attendance_manager.h"
#include <string>

namespace attendance
{
    /**
     * @brief abstract interface for data storage
     */
    class AttendanceRepository
    {
    public:
        virtual ~AttendanceRepository() = default; // virtual destructor for correct deletion of derived objects

        /**
         * @brief saves attendance data
         * @param manager attendance data
         * @param filename file name
         */
        virtual void save(
            const AttendanceManager& manager,
            const std::string& filename
        ) = 0;

        /**
         * @brief loads attendance data
         * @param manager attendance data
         * @param filename file name
         * @return true if data was loaded successfully
         */
        virtual bool load(
            AttendanceManager& manager,
            const std::string& filename
        ) = 0;
    };
}