#include "mainwindow.h"

#include "file_attendance_repository.h"
#include "student.h"
#include "lesson.h"
#include "lesson_group.h"
#include "attendance_record.h"
#include "report_generator.h"

// qt widgets and layouts
#include <QTabWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QLineEdit>
#include <QLabel>
#include <QStringList>
#include <QAbstractItemView>
#include <QStackedWidget>
#include <QFrame>

#include <exception>

using namespace attendance;

// use the default data file if no path is specified
#ifndef ATTENDANCE_DATA_FILE
#define ATTENDANCE_DATA_FILE "attendance_data.txt"
#endif
#ifndef ATTENDANCE_DEMO_FILE
#define ATTENDANCE_DEMO_FILE "attendance_demo.txt"
#endif

// initialize the main window and repository
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    repository(std::make_unique<FileAttendanceRepository>()),
    studentsTable(nullptr),
    lessonsTable(nullptr),
    attendanceTable(nullptr),
    groupsTable(nullptr)
{
    setWindowTitle("attendance system");
    resize(1100, 750);

    setStyleSheet(R"(
        QMainWindow {
            background-color: #f7f2f7;
        }

        QTabWidget::pane {
            background-color: #f7f2f7;
            border: none;
            padding: 12px;
        }

        QTabBar {
            background-color: #211923;
        }

        QTabBar::tab {
            background-color: #382b3a;
            color: #eadde8;
            padding: 13px 25px;
            margin-right: 2px;
            border: none;
            font-size: 13px;
            font-weight: bold;
        }

        QTabBar::tab:selected {
            background-color: #d9579b;
            color: white;
        }

        QTabBar::tab:hover:!selected {
            background-color: #594052;
        }

        QWidget {
            color: #39283a;
            font-family: "Segoe UI";
            font-size: 13px;
        }

        QTableWidget {
            background-color: #ffffff;
            alternate-background-color: #f8edf4;
            color: #39283a;
            gridline-color: #eadde8;
            border: 1px solid #eadde8;
            border-radius: 9px;
            selection-background-color: #e9b8d0;
            selection-color: #39283a;
            padding: 4px;
        }

        QTableWidget::item {
            padding: 7px;
            border: none;
        }

        QTableWidget::item:selected {
            background-color: #e9b8d0;
            color: #39283a;
        }

        QHeaderView::section {
            background-color: #45213f;
            color: #ffffff;
            padding: 11px;
            border: none;
            font-weight: bold;
        }

        QPushButton {
            background-color: #d9579b;
            color: white;
            border: none;
            border-radius: 9px;
            padding: 11px 20px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #bd4385;
        }

        QPushButton:pressed {
            background-color: #963466;
        }

        QLabel {
            color: #45213f;
            font-weight: bold;
            padding: 5px;
        }

        QLineEdit, QComboBox, QSpinBox {
            background-color: white;
            color: #39283a;
            border: 1px solid #d9bfd2;
            border-radius: 7px;
            padding: 8px;
        }

        QLineEdit:focus, QComboBox:focus, QSpinBox:focus {
            border: 2px solid #d9579b;
        }

        QDialog, QMessageBox {
            background-color: #f7f2f7;
        }

        QScrollBar:vertical {
            background-color: #f7f2f7;
            width: 10px;
            margin: 0;
        }

        QScrollBar::handle:vertical {
            background-color: #d9bfd2;
            border-radius: 5px;
            min-height: 25px;
        }

        QScrollBar::handle:vertical:hover {
            background-color: #d9579b;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }
    )");

    // create the application interface
    createInterface();

    // load saved data
    try
    {
        bool loaded = repository->load(manager, ATTENDANCE_DATA_FILE);

        if (!loaded)
        {
            loaded = repository->load(manager, ATTENDANCE_DEMO_FILE);
        }

        if (!loaded)
        {
            QMessageBox::information(
                this,
                "information",
                "No saved data found"
            );
        }
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(
            this,
            "loading error",
            QString::fromStdString(error.what())
        );
    }

    // update all tables and dashboard
    refreshStudents();
    refreshLessons();
    refreshAttendance();
    refreshGroups();
    refreshDashboard();
}

// use the default destructor
MainWindow::~MainWindow() = default;


// create the main application interface
void MainWindow::createInterface()
{
    auto *central = new QWidget;
    auto *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    auto *sidebar = new QWidget;
    sidebar->setFixedWidth(210);
    sidebar->setStyleSheet(
        "background-color: #211923;"
        );

    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(15, 25, 15, 20);
    sidebarLayout->setSpacing(10);

    auto *logo = new QLabel("✧♡ attendance");
    logo->setStyleSheet(
        "color: #f0bfd8;"
        "font-size: 21px;"
        "font-weight: bold;"
        "padding: 10px;"
        );

    auto *subtitle = new QLabel("student management");
    subtitle->setStyleSheet(
        "color: #bda7bb;"
        "font-size: 10px;"
        "padding-left: 12px;"
        );

    sidebarLayout->addWidget(logo);
    sidebarLayout->addWidget(subtitle);
    sidebarLayout->addSpacing(25);

    auto *pages = new QStackedWidget;

    auto *dashboardPage = new QWidget;
    auto *dashboardLayout = new QVBoxLayout(dashboardPage);
    dashboardLayout->setContentsMargins(30, 25, 30, 25);
    dashboardLayout->setSpacing(18);

    auto *dashboardTitle = new QLabel("dashboard ♡");
    dashboardTitle->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #45213f;"
        );

    dashboardLayout->addWidget(dashboardTitle);

    auto *cardsLayout = new QHBoxLayout;

    auto createCard = [](const QString& title,
                         const QString& objectName)
    {
        auto *card = new QFrame;
        card->setObjectName("dashboardCard");
        card->setStyleSheet(
            "QFrame#dashboardCard {"
            "background-color: white;"
            "border: 1px solid #eadde8;"
            "border-radius: 12px;"
            "}"
            );

        auto *layout = new QVBoxLayout(card);

        auto *name = new QLabel(title);
        name->setStyleSheet(
            "color: #806d80;"
            "font-size: 12px;"
            "font-weight: bold;"
            );

        auto *value = new QLabel("0");
        value->setObjectName(objectName);
        value->setStyleSheet(
            "color: #d9579b;"
            "font-size: 30px;"
            "font-weight: bold;"
            );

        layout->addWidget(name);
        layout->addWidget(value);

        return card;
    };

    cardsLayout->addWidget(
        createCard("total students", "studentsCount")
        );
    cardsLayout->addWidget(
        createCard("total lessons", "lessonsCount")
        );
    cardsLayout->addWidget(
        createCard("assigned groups", "groupsCount")
        );

    dashboardLayout->addLayout(cardsLayout);

    auto *welcomeCard = new QFrame;
    welcomeCard->setStyleSheet(
        "background-color: #45213f;"
        "border-radius: 14px;"
        );

    auto *welcomeLayout = new QVBoxLayout(welcomeCard);

    auto *welcomeText = new QLabel(
        "manage students, lessons and attendance "
        "in one place."
        );
    welcomeText->setStyleSheet(
        "color: white;"
        "font-size: 13px;"
        );
    welcomeText->setWordWrap(true);

    welcomeLayout->addWidget(welcomeText);

    dashboardLayout->addWidget(welcomeCard);
    dashboardLayout->addStretch();

    pages->addWidget(dashboardPage);

    // create the students page and table
    auto *studentsPage = new QWidget;
    auto *studentsLayout = new QVBoxLayout(studentsPage);

    studentsTable = new QTableWidget;
    studentsTable->setColumnCount(6);
    studentsTable->setHorizontalHeaderLabels({
        "id", "first name", "last name",
        "group", "faculty", "course"
    });
    studentsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );
    studentsTable->setAlternatingRowColors(true);
    studentsTable->setShowGrid(false);
    studentsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );
    studentsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    auto *addStudentButton = new QPushButton("add student");

    studentsLayout->addWidget(studentsTable);
    studentsLayout->addWidget(addStudentButton);

    // connect the button to the add student function
    connect(addStudentButton, &QPushButton::clicked,
            this, [this]() { addStudent(); });

    pages->addWidget(studentsPage);

    // create the lessons page and table
    auto *lessonsPage = new QWidget;
    auto *lessonsLayout = new QVBoxLayout(lessonsPage);

    lessonsTable = new QTableWidget;
    lessonsTable->setColumnCount(5);
    lessonsTable->setHorizontalHeaderLabels({
        "id", "subject", "date", "time", "type"
    });
    lessonsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );
    lessonsTable->setAlternatingRowColors(true);
    lessonsTable->setShowGrid(false);
    lessonsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );
    lessonsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    auto *addLessonButton = new QPushButton("add lesson");

    lessonsLayout->addWidget(lessonsTable);
    lessonsLayout->addWidget(addLessonButton);

    // connect the button to the add lesson function
    connect(addLessonButton, &QPushButton::clicked,
            this, [this]() { addLesson(); });

    pages->addWidget(lessonsPage);

    // create the attendance page and tables
    auto *attendancePage = new QWidget;
    auto *attendanceLayout = new QVBoxLayout(attendancePage);

    auto *recordsLabel = new QLabel("attendance records");

    attendanceTable = new QTableWidget;
    attendanceTable->setColumnCount(4);
    attendanceTable->setHorizontalHeaderLabels({
        "record id", "student id", "lesson id", "status"
    });
    attendanceTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );
    attendanceTable->setAlternatingRowColors(true);
    attendanceTable->setShowGrid(false);
    attendanceTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );
    attendanceTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    auto *groupsLabel = new QLabel("assigned groups");

    groupsTable = new QTableWidget;
    groupsTable->setColumnCount(3);
    groupsTable->setHorizontalHeaderLabels({
        "lesson id", "subject", "group"
    });
    groupsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );
    groupsTable->setAlternatingRowColors(true);
    groupsTable->setShowGrid(false);
    groupsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );
    groupsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    // create buttons for group assignment and attendance
    auto *buttonsLayout = new QHBoxLayout;

    auto *assignButton = new QPushButton("assign group");
    auto *markButton = new QPushButton("mark attendance");

    buttonsLayout->addWidget(assignButton);
    buttonsLayout->addWidget(markButton);

    attendanceLayout->addWidget(recordsLabel);
    attendanceLayout->addWidget(attendanceTable, 2);
    attendanceLayout->addWidget(groupsLabel);
    attendanceLayout->addWidget(groupsTable, 1);
    attendanceLayout->addLayout(buttonsLayout);

    // connect buttons to attendance functions
    connect(assignButton, &QPushButton::clicked,
            this, [this]() { assignGroup(); });

    connect(markButton, &QPushButton::clicked,
            this, [this]() { markAttendance(); });

    pages->addWidget(attendancePage);

    // create the reports page
    auto *reportsPage = new QWidget;
    auto *reportsLayout = new QVBoxLayout(reportsPage);

    auto *reportButton = new QPushButton("show student report");

    reportsLayout->addWidget(reportButton);
    reportsLayout->addStretch();

    // connect the button to the report function
    connect(reportButton, &QPushButton::clicked,
            this, [this]() { showReport(); });

    pages->addWidget(reportsPage);

    // create sidebar navigation buttons
    QStringList names = {
        "dashboard",
        "students",
        "lessons",
        "attendance",
        "reports"
    };

    for (int i = 0; i < names.size(); ++i)
    {
        auto *button = new QPushButton(names[i]);
        button->setCursor(Qt::PointingHandCursor);
        button->setStyleSheet(
            "QPushButton {"
            "background-color: transparent;"
            "color: #eadde8;"
            "text-align: left;"
            "padding: 12px;"
            "border-radius: 8px;"
            "font-size: 13px;"
            "}"
            "QPushButton:hover {"
            "background-color: #594052;"
            "}"
            );

        sidebarLayout->addWidget(button);

        connect(button, &QPushButton::clicked,
                pages, [pages, i]() {
                    pages->setCurrentIndex(i);
                });
    }

    sidebarLayout->addStretch();

    // add the sidebar and pages to the main layout
    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages, 1);

    setCentralWidget(central);
}

// update the students table
void MainWindow::refreshStudents()
{
    const auto& students = manager.getStudents();

    studentsTable->setRowCount(0);

    for (const auto& student : students)
    {
        int row = studentsTable->rowCount();
        studentsTable->insertRow(row);

        studentsTable->setItem(row, 0,
                               new QTableWidgetItem(QString::number(student.getID())));
        studentsTable->setItem(row, 1,
                               new QTableWidgetItem(QString::fromStdString(student.getFirstName())));
        studentsTable->setItem(row, 2,
                               new QTableWidgetItem(QString::fromStdString(student.getLastName())));
        studentsTable->setItem(row, 3,
                               new QTableWidgetItem(QString::fromStdString(student.getGroup())));
        studentsTable->setItem(row, 4,
                               new QTableWidgetItem(QString::fromStdString(student.getFaculty())));
        studentsTable->setItem(row, 5,
                               new QTableWidgetItem(QString::number(student.getCourse())));
    }

    refreshDashboard();
}

// update the lessons table
void MainWindow::refreshLessons()
{
    const auto& lessons = manager.getLessons();

    lessonsTable->setRowCount(0);

    for (const auto& lesson : lessons)
    {
        int row = lessonsTable->rowCount();
        lessonsTable->insertRow(row);

        QString type = lesson.getType() == LessonType::Lecture
                           ? "lecture" : "seminar";

        lessonsTable->setItem(row, 0,
                              new QTableWidgetItem(QString::number(lesson.getID())));
        lessonsTable->setItem(row, 1,
                              new QTableWidgetItem(QString::fromStdString(lesson.getSubject())));
        lessonsTable->setItem(row, 2,
                              new QTableWidgetItem(QString::fromStdString(lesson.getDate())));
        lessonsTable->setItem(row, 3,
                              new QTableWidgetItem(QString::fromStdString(lesson.getTime())));
        lessonsTable->setItem(row, 4,
                              new QTableWidgetItem(type));
    }

    refreshDashboard();
}

// update the attendance table
void MainWindow::refreshAttendance()
{
    const auto& records = manager.getAttendanceRecords();

    attendanceTable->setRowCount(0);

    for (const auto& record : records)
    {
        int row = attendanceTable->rowCount();
        attendanceTable->insertRow(row);

        QString status = record.getStatus() == AttendanceStatus::Present
                             ? "present" : "absent";

        attendanceTable->setItem(row, 0,
                                 new QTableWidgetItem(QString::number(record.getID())));
        attendanceTable->setItem(row, 1,
                                 new QTableWidgetItem(QString::number(record.getStudentID())));
        attendanceTable->setItem(row, 2,
                                 new QTableWidgetItem(QString::number(record.getLessonID())));
        attendanceTable->setItem(row, 3,
                                 new QTableWidgetItem(status));
    }
}

// update the assigned groups table
void MainWindow::refreshGroups()
{
    const auto& groups = manager.getLessonGroups();
    const auto& lessons = manager.getLessons();

    groupsTable->setRowCount(0);

    for (const auto& group : groups)
    {
        int row = groupsTable->rowCount();
        groupsTable->insertRow(row);

        // find the lesson subject by its ID
        QString subject = "unknown lesson";

        for (const auto& lesson : lessons)
        {
            if (lesson.getID() == group.getLessonID())
            {
                subject = QString::fromStdString(lesson.getSubject());
                break;
            }
        }

        groupsTable->setItem(row, 0,
                             new QTableWidgetItem(QString::number(group.getLessonID())));
        groupsTable->setItem(row, 1,
                             new QTableWidgetItem(subject));
        groupsTable->setItem(row, 2,
                             new QTableWidgetItem(QString::fromStdString(group.getGroup())));
    }

    refreshDashboard();
}

// add a new student
void MainWindow::addStudent()
{
    bool ok;

    // get student information from the user
    int id = QInputDialog::getInt(this, "add student",
                                  "student id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    QString firstName = QInputDialog::getText(this, "add student",
                                              "first name:", QLineEdit::Normal, "", &ok);
    if (!ok || firstName.isEmpty()) return;

    QString lastName = QInputDialog::getText(this, "add student",
                                             "last name:", QLineEdit::Normal, "", &ok);
    if (!ok || lastName.isEmpty()) return;

    QString group = QInputDialog::getText(this, "add student",
                                          "group:", QLineEdit::Normal, "", &ok);
    if (!ok || group.isEmpty()) return;

    QString faculty = QInputDialog::getText(this, "add student",
                                            "faculty:", QLineEdit::Normal, "", &ok);
    if (!ok || faculty.isEmpty()) return;

    int course = QInputDialog::getInt(this, "add student",
                                      "course:", 1, 1, 6, 1, &ok);
    if (!ok) return;

    try
    {
        manager.addStudent(Student(
            id,
            firstName.toStdString(),
            lastName.toStdString(),
            group.toStdString(),
            faculty.toStdString(),
            course
            ));

        refreshStudents();
        saveData();

        QMessageBox::information(this, "success", "student added.");
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "error",
                             QString::fromStdString(error.what()));
    }
}

// add a new lesson
void MainWindow::addLesson()
{
    bool ok;

    // get lesson information from the user
    int id = QInputDialog::getInt(this, "add lesson",
                                  "lesson id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    QString subject = QInputDialog::getText(this, "add lesson",
                                            "subject:", QLineEdit::Normal, "", &ok);
    if (!ok || subject.isEmpty()) return;

    QString date = QInputDialog::getText(this, "add lesson",
                                         "date:", QLineEdit::Normal, "12.12.2026", &ok);
    if (!ok || date.isEmpty()) return;

    QString time = QInputDialog::getText(this, "add lesson",
                                         "time:", QLineEdit::Normal, "10:00", &ok);
    if (!ok || time.isEmpty()) return;

    QStringList types = {"lecture", "seminar"};

    QString type = QInputDialog::getItem(this, "add lesson",
                                         "lesson type:", types, 0, false, &ok);
    if (!ok) return;

    // convert the selected type to the lesson enum
    LessonType lessonType = type == "lecture"
                                ? LessonType::Lecture : LessonType::Seminar;

    try
    {
        manager.addLesson(Lesson(
            id,
            subject.toStdString(),
            date.toStdString(),
            time.toStdString(),
            lessonType
            ));

        refreshLessons();
        saveData();

        QMessageBox::information(this, "success", "lesson added.");
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "error",
                             QString::fromStdString(error.what()));
    }
}

// assign a group to a lesson
void MainWindow::assignGroup()
{
    bool ok;

    // get lesson ID and group name from the user
    int lessonID = QInputDialog::getInt(this, "assign group",
                                        "lesson id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    QString group = QInputDialog::getText(this, "assign group",
                                          "group:", QLineEdit::Normal, "", &ok);
    if (!ok || group.isEmpty()) return;

    try
    {
        manager.addLessonGroup(
            LessonGroup(lessonID, group.toStdString())
            );

        refreshGroups();
        refreshDashboard();
        saveData();

        QMessageBox::information(this, "success", "group assigned.");
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "error",
                             QString::fromStdString(error.what()));
    }
}

// add an attendance record
void MainWindow::markAttendance()
{
    bool ok;

    // get attendance record information from the user
    int id = QInputDialog::getInt(this, "mark attendance",
                                  "record id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    int studentID = QInputDialog::getInt(this, "mark attendance",
                                         "student id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    int lessonID = QInputDialog::getInt(this, "mark attendance",
                                        "lesson id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    QStringList statuses = {"present", "absent"};

    QString status = QInputDialog::getItem(this, "mark attendance",
                                           "status:", statuses, 0, false, &ok);
    if (!ok) return;

    // convert the selected status to the attendance enum
    AttendanceStatus attendanceStatus = status == "present"
                                            ? AttendanceStatus::Present : AttendanceStatus::Absent;

    try
    {
        manager.addAttendanceRecord(AttendanceRecord(
            id, studentID, lessonID, attendanceStatus
            ));

        refreshAttendance();
        saveData();

        QMessageBox::information(this, "success",
                                 "attendance recorded.");
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "error",
                             QString::fromStdString(error.what()));
    }
}

// show the attendance report for a student
void MainWindow::showReport()
{
    bool ok;

    int studentID = QInputDialog::getInt(this, "student report",
                                         "student id:", 1, 1, 100000, 1, &ok);
    if (!ok) return;

    try
    {
        std::string report =
            ReportGenerator::generateStudentReport(manager, studentID);

        QMessageBox::information(
            this,
            "student report",
            QString::fromStdString(report)
            );
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "error",
                             QString::fromStdString(error.what()));
    }
}

// save application data to a file
void MainWindow::saveData()
{
    try
    {
        repository->save(manager, ATTENDANCE_DATA_FILE);
    }
    catch (const std::exception& error)
    {
        QMessageBox::warning(this, "saving error",
                             QString::fromStdString(error.what()));
    }
}

// save data when the application is closed
void MainWindow::closeEvent(QCloseEvent *event)
{
    saveData();
    event->accept();
}

// update dashboard statistics
void MainWindow::refreshDashboard()
{
    // find dashboard labels by their object names
    auto *studentsCount = findChild<QLabel*>("studentsCount");
    auto *lessonsCount = findChild<QLabel*>("lessonsCount");
    auto *groupsCount = findChild<QLabel*>("groupsCount");

    if (studentsCount)
        studentsCount->setText(
            QString::number(manager.getStudents().size())
            );

    if (lessonsCount)
        lessonsCount->setText(
            QString::number(manager.getLessons().size())
            );

    if (groupsCount)
        groupsCount->setText(
            QString::number(manager.getLessonGroups().size())
            );
}
