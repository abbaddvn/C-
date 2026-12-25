#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>

struct Employee {
    std::string fullName;
    int experience;
    bool hasClearance;
};

Employee moreExperiencedV(Employee first, Employee second) {
    return second.experience > first.experience ? second : first;
}

const Employee* moreExperiencedP(const Employee* first, const Employee* second) {
    return second->experience > first->experience ? second : first;
}

const Employee& moreExperiencedR(const Employee& first, const Employee& second) {
    return second.experience > first.experience ? second : first;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int count = 3;
    Employee* employees = new Employee[count]{
        {"Анна Сергеевна Иванова", 4, false},
        {"Иван Петрович Смирнов", 2, true},
        {"Екатерина Олеговна Кузнецова", 7, false}
    };

    Employee bestV = employees[0];
    const Employee* bestP = &employees[0];
    const Employee* bestR = &employees[0];

    for (int i = 1; i < count; ++i) {
        bestV = moreExperiencedV(bestV, employees[i]);
        bestP = moreExperiencedP(bestP, &employees[i]);
        bestR = &moreExperiencedR(*bestR, employees[i]);
    }

    std::cout << "По значению: " << bestV.fullName << '\n';
    std::cout << "По указателю: " << bestP->fullName << '\n';
    std::cout << "По ссылке: " << bestR->fullName << '\n';

    bool same = bestV.fullName == bestP->fullName
        && bestV.experience == bestP->experience
        && bestV.hasClearance == bestP->hasClearance
        && bestP == bestR;

    std::cout << "Результаты совпали: " << (same ? "да" : "нет") << '\n';

    delete[] employees;
    return same ? 0 : 1;
}
