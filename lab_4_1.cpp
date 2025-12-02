// DiamondProblem.cpp
#include <iostream>
#include <string>

using namespace std;

// Базовый класс
class Device {
protected:
    string name;
public:
    Device(const string& n) : name(n) {}
    virtual ~Device() {}

    virtual void turnOn() {
        cout << name << ": Device is turning on" << endl;
    }
};

// Классы с множественным наследованием (виртуальное наследование)
class Printer : virtual public Device {
public:
    Printer(const string& n) : Device(n + " Printer") {}

    void printDocument() {
        cout << name << ": Printing document" << endl;
    }
};

class Scanner : virtual public Device {
public:
    Scanner(const string& n) : Device(n + " Scanner") {}

    void scanDocument() {
        cout << name << ": Scanning document" << endl;
    }
};

// Класс с множественным наследованием
class MultiFunctionPrinter : public Printer, public Scanner {
public:
    MultiFunctionPrinter(const string& n)
        : Device(n), Printer(n), Scanner(n) {}

    void copyDocument() {
        cout << name << ": Copying document" << endl;
        scanDocument();
        printDocument();
    }

    // Переопределяем метод для решения проблемы ромба
    void turnOn() override {
        cout << name << ": MFP is starting up" << endl;
    }
};





// ComplexNumber.cpp
#include <iostream>
#include <cmath>

using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    Complex(double r = 0.0, double i = 0.0) : real(r), imag(i) {}

    // Геттеры
    double getReal() const { return real; }
    double getImag() const { return imag; }

    // Сеттеры
    void setReal(double r) { real = r; }
    void setImag(double i) { imag = i; }

    // Перегрузка оператора сложения
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    // Перегрузка оператора вычитания
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imag - other.imag);
    }

    // Перегрузка оператора умножения
    Complex operator*(const Complex& other) const {
        return Complex(
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        );
    }

    // Перегрузка оператора присваивания
    Complex& operator=(const Complex& other) {
        if (this != &other) {
            real = other.real;
            imag = other.imag;
        }
        return *this;
    }

    // Перегрузка оператора сравнения
    bool operator==(const Complex& other) const {
        return (real == other.real) && (imag == other.imag);
    }

    // Перегрузка оператора вывода
    friend ostream& operator<<(ostream& os, const Complex& c) {
        os << c.real;
        if (c.imag >= 0)
            os << " + " << c.imag << "i";
        else
            os << " - " << -c.imag << "i";
        return os;
    }

    // Перегрузка оператора ввода
    friend istream& operator>>(istream& is, Complex& c) {
        cout << "Enter real part: ";
        is >> c.real;
        cout << "Enter imaginary part: ";
        is >> c.imag;
        return is;
    }

    // Метод для вычисления модуля
    double magnitude() const {
        return sqrt(real * real + imag * imag);
    }
};




// ObjectsAsArguments.cpp
#include <iostream>
#include <vector>

using namespace std;

class Student {
private:
    string name;
    int age;
    vector<double> grades;

public:
    Student(const string& n = "", int a = 0) : name(n), age(a) {}

    // Геттеры
    string getName() const { return name; }
    int getAge() const { return age; }
    const vector<double>& getGrades() const { return grades; }

    // Сеттеры
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }

    void addGrade(double grade) {
        grades.push_back(grade);
    }

    double calculateAverage() const {
        if (grades.empty()) return 0.0;

        double sum = 0.0;
        for (double grade : grades) {
            sum += grade;
        }
        return sum / grades.size();
    }

    void displayInfo() const {
        cout << "Student: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Grades: ";
        for (double grade : grades) {
            cout << grade << " ";
        }
        cout << endl;
        cout << "Average: " << calculateAverage() << endl;
    }
};

class Group {
private:
    string groupName;
    vector<Student> students;

public:
    Group(const string& name) : groupName(name) {}

    // Функция, принимающая объект Student в качестве аргумента
    void addStudent(const Student& student) {
        students.push_back(student);
        cout << "Added student: " << student.getName() << " to group: " << groupName << endl;
    }

    // Функция, принимающая вектор объектов Student
    void addStudents(const vector<Student>& newStudents) {
        for (const auto& student : newStudents) {
            addStudent(student);
        }
    }

    // Функция, возвращающая объект Student
    Student findStudent(const string& name) const {
        for (const auto& student : students) {
            if (student.getName() == name) {
                return student;
            }
        }
        return Student(); // возвращаем пустой объект
    }

    // Функция, принимающая два объекта Student
    static void compareStudents(const Student& s1, const Student& s2) {
        cout << "Comparing students:" << endl;
        cout << s1.getName() << " average: " << s1.calculateAverage() << endl;
        cout << s2.getName() << " average: " << s2.calculateAverage() << endl;

        if (s1.calculateAverage() > s2.calculateAverage()) {
            cout << s1.getName() << " has higher average" << endl;
        }
        else if (s1.calculateAverage() < s2.calculateAverage()) {
            cout << s2.getName() << " has higher average" << endl;
        }
        else {
            cout << "Both students have equal averages" << endl;
        }
    }

    void displayAllStudents() const {
        cout << "\nGroup: " << groupName << endl;
        cout << "Students list:" << endl;
        for (const auto& student : students) {
            student.displayInfo();
            cout << "-------------------" << endl;
        }
    }

    double calculateGroupAverage() const {
        if (students.empty()) return 0.0;

        double totalSum = 0.0;
        int totalGrades = 0;

        for (const auto& student : students) {
            const auto& grades = student.getGrades();
            for (double grade : grades) {
                totalSum += grade;
                totalGrades++;
            }
        }

        return totalSum / totalGrades;
    }
};



int main() {
        cout <<"Exercise 1" << endl;
        MultiFunctionPrinter mfp("OfficeJet");

        // Без виртуального наследования была бы неоднозначность
        mfp.turnOn();       // Вызывается один раз
        mfp.printDocument();
        mfp.scanDocument();
        mfp.copyDocument();

        cout << "\nExercise 2" << endl;
        Complex a(3, 4);
        Complex b(1, 2);

        cout << "Complex number a: " << a << endl;
        cout << "Complex number b: " << b << endl;
        cout << "Magnitude of a: " << a.magnitude() << endl;

        Complex c = a + b;
        cout << "a + b = " << c << endl;

        Complex d = a * b;
        cout << "a * b = " << d << endl;

        Complex e;
        cout << "Enter new complex number:" << endl;
        cin >> e;
        cout << "You entered: " << e << endl;


        cout << "\nExercise 3" << endl;
        // Создаем студентов
        Student student1("John Doe", 20);
        student1.addGrade(85.5);
        student1.addGrade(90.0);
        student1.addGrade(78.5);

        Student student2("Jane Smith", 21);
        student2.addGrade(92.0);
        student2.addGrade(88.5);
        student2.addGrade(95.0);

        Student student3("Bob Johnson", 19);
        student3.addGrade(75.0);
        student3.addGrade(82.0);
        student3.addGrade(79.5);

        // Создаем группу и добавляем студентов
        Group csGroup("Computer Science 101");
        csGroup.addStudent(student1);
        csGroup.addStudent(student2);

        // Используем функцию, принимающую вектор объектов
        vector<Student> moreStudents = { student3 };
        csGroup.addStudents(moreStudents);

        // Отображаем информацию
        csGroup.displayAllStudents();

        // Используем статическую функцию для сравнения
        Group::compareStudents(student1, student2);

        // Используем функцию, возвращающую объект
        Student foundStudent = csGroup.findStudent("Jane Smith");
        cout << "\nFound student: " << foundStudent.getName() << endl;

        cout << "\nGroup average: " << csGroup.calculateGroupAverage() << endl;

    return 0;
}