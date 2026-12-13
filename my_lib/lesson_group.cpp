#include "lesson_group.h"
#include <stdexcept>

namespace attendance {
    LessonGroup::LessonGroup(int lessonID, const std::string& group)
        :lessonID(lessonID), group(group)
    {
        // data validation
        if (lessonID <= 0) throw std::invalid_argument("lesson ID must be positive");
        if (group.empty()) throw std::invalid_argument("group can't be empty");
    }

    int LessonGroup::getLessonID() const { return lessonID; }
    std::string LessonGroup::getGroup() const { return group; }

    void LessonGroup::setGroup(const std::string& group)
    {
        if (group.empty()) throw std::invalid_argument("group can't be empty");
        this->group = group;
    }
}