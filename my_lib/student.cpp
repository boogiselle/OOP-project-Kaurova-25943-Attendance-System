#include "student.h"
#include <stdexcept>

namespace attendance {
	Student::Student(int id, const std::string& firstName, const std::string& lastName, const std::string& group, const std::string& faculty, int course)
		:id(id), firstName(firstName), lastName(lastName), group(group), faculty(faculty), course(course)
	{
		// validate student data
		if (id <= 0) throw std::invalid_argument("ID must be positive");
		if (firstName.empty() || lastName.empty()) throw std::invalid_argument("name can't be empty");
		if (group.empty() || faculty.empty()) throw std::invalid_argument("group and faculty can't be empty");
		if (course <= 0) throw std::invalid_argument("course number must be positive");
	}

	int Student::getID() const { return id; }
	std::string Student::getFirstName() const { return firstName; }
	std::string Student::getLastName() const { return lastName; }
	std::string Student::getGroup() const { return group; }
	std::string Student::getFaculty() const { return faculty; }
	int Student::getCourse() const { return course; }

	void Student::setFirstName(const std::string& firstName)
	{
		if (firstName.empty()) throw std::invalid_argument("first name can't be empty");

		this->firstName = firstName;
	}

	void Student::setLastName(const std::string& lastName)
	{
		if (lastName.empty()) throw std::invalid_argument("last name can't be empty");

		this->lastName = lastName;
	}

	void Student::setGroup(const std::string& group)
	{
		if (group.empty()) throw std::invalid_argument("group can't be empty");

		this->group = group;
	}

	void Student::setFaculty(const std::string& faculty)
	{
		if (faculty.empty()) throw std::invalid_argument("faculty can't be empty");

		this->faculty = faculty;
	}

	void Student::setCourse(int course)
	{
		if (course <= 0) throw std::invalid_argument("course must be positive");

		this->course = course;
	}
}