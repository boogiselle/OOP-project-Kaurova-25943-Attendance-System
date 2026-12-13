#pragma once
#include <QMainWindow>
#include <memory>
#include "attendance_manager.h"
#include "attendance_repository.h"

// forward declarations
class QTableWidget;
class QCloseEvent;

//main window of the application
class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    //handle window closing
    void closeEvent(QCloseEvent *event) override;

private:
    attendance::AttendanceManager manager;
    // repository for saving and loading data
    std::unique_ptr<attendance::AttendanceRepository> repository;

    // tables for displaying data
    QTableWidget *studentsTable;
    QTableWidget *lessonsTable;
    QTableWidget *attendanceTable;
    QTableWidget *groupsTable;

    // create the application interface
    void createInterface();

    // update table contents
    void refreshStudents();
    void refreshLessons();
    void refreshAttendance();
    void refreshGroups();
    //update dashboard
    void refreshDashboard();

    // handle user actions
    void addStudent();
    void addLesson();
    void assignGroup();
    void markAttendance();
    void showReport();
    //save application data
    void saveData();
};
