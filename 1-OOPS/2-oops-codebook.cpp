// C++17 OOP CODEBOOK | University management system
// Companion: 1-oops-guide.md. Search the [G...] markers or use guide links.
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -g 2-oops-codebook.cpp -o oops
// Run: ./oops   (assertions are intentional; do not define NDEBUG for this demo).
// Raw ownership is taught deliberately; prefer standard containers in production.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace std;

namespace university {

// [G1] Object/class, constructor categories, access control, initialization.
struct ImplicitDefault { int value = 0; };  // implicit default constructor
class CourseCredits {
    int credits_ = 0;
public:
    CourseCredits() = default;             // explicitly defaulted
    explicit CourseCredits(int credits) : credits_(credits) {
        if (credits < 0) throw std::invalid_argument("negative credits");
    }
    int value() const { return credits_; }
    CourseCredits operator+(const CourseCredits& rhs) const {
        if (credits_ > std::numeric_limits<int>::max() - rhs.credits_)
            throw std::overflow_error("credit sum overflow");
        return CourseCredits(credits_ + rhs.credits_);
    }
    bool operator==(const CourseCredits& rhs) const { return credits_ == rhs.credits_; }
    friend std::ostream& operator<<(std::ostream& os, const CourseCredits& c) {
        return os << c.credits_;
    }
};

// [G2] Abstraction: pure virtual interface and pure virtual destructor.
class IPerson {
public:
    virtual void introduce() const = 0;
    virtual void getInfo() const = 0;
    virtual ~IPerson() = 0;
};
IPerson::~IPerson() = default;  // pure virtual destructor still needs a definition

// [G3] Person: concrete class, const identity, this, const methods, static count.
class Person : public IPerson {
    const int id_;                     // immutable identity
    int age_;
    std::string name_;
    static int population_;            // traditional out-of-class definition below
protected:
    void printIdentity() const {
        std::cout << '#' << id_ << ": " << name_ << ", age " << age_;
    }
public:
    explicit Person(int age = 0) : Person(age, "Default", 0) {} // default AND parameterized; delegates
    Person(int age, const std::string& name, int id = 0)
        : id_(id), age_(age), name_(name) {
        if (age < 0 || id < 0) throw std::invalid_argument("invalid identity");
        ++population_;
    }
    Person(const Person& p) : id_(p.id_), age_(p.age_), name_(p.name_) {
        ++population_;                 // copied objects also count as live objects
    }
    Person& operator=(const Person& p) {
        if (this != &p) {
            name_ = p.name_;           // copy mutable state; retain destination ID
            age_ = p.age_;
        }
        return *this;
    }
    int id() const { return id_; }
    int age() const { return age_; }
    const std::string& name() const { return name_; } // borrowed reference
    void setAge(int age) {
        if (age < 0) throw std::invalid_argument("negative age");
        this->age_ = age;
    }
    void setName(const std::string& name) { this->name_ = name; }
    // Toy predicate retained from the original notes, NOT a legal eligibility test.
    bool isVoteEligible(const bool hasSSN) const { return hasSSN && age_ >= 18; }
    static int getPopulation() { return population_; }
    void introduce() const override { std::cout << "Person " << name_ << '\n'; }
    void getInfo() const override { printIdentity(); std::cout << '\n'; }
    ~Person() override { --population_; std::cout << "~Person " << id_ << '\n'; }
};
int Person::population_ = 0;

// [G4] Raw 1D allocation, deep copy, Rule of Three, self-assignment.
// In real code, use std::array<int, 3> for this fixed-size resource.
class Marks {
    int* data_;
public:
    Marks(int a = 0, int b = 0, int c = 0) : data_(new int[3]{a, b, c}) {}
    Marks(const Marks& m) : Marks(m.at(0), m.at(1), m.at(2)) {}
    Marks& operator=(const Marks& m) {
        if (this != &m) std::copy_n(m.data_, 3, data_);
        return *this;
    }
    ~Marks() { delete[] data_; }
    int& at(std::size_t i) {
        if (i >= 3) throw std::out_of_range("marks index");
        return data_[i];
    }
    int at(std::size_t i) const {
        if (i >= 3) throw std::out_of_range("marks index");
        return data_[i];
    }
    void swap(Marks& m) noexcept { std::swap(data_, m.data_); }
};

// [G5] Raw 2D allocation, deep copy, Rule of Three. Each row is a separate allocation.
class Matrix {
    int size_ = 0;
    int** rows_ = nullptr;
    static void release(int** rows, int n) noexcept {
        if (!rows) return;
        for (int i = 0; i < n; ++i) delete[] rows[i];
        delete[] rows;
    }
    static int** allocate(int n) {
        if (n < 0) throw std::invalid_argument("negative matrix size");
        if (n == 0) return nullptr;
        int** rows = new int*[n]{};     // null-initialize row pointers
        try {
            for (int i = 0; i < n; ++i) rows[i] = new int[n]{};
        } catch (...) {
            release(rows, n);          // also safe for null, not-yet-allocated rows
            throw;
        }
        return rows;
    }
    void check(int i, int j) const {
        if (i < 0 || j < 0 || i >= size_ || j >= size_)
            throw std::out_of_range("matrix index");
    }
public:
    explicit Matrix(int n = 3) : size_(n), rows_(allocate(n)) {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) rows_[i][j] = i + j;
    }
    Matrix(const Matrix& m) : Matrix(m.size_) {  // deep copy
        for (int i = 0; i < size_; ++i) std::copy_n(m.rows_[i], size_, rows_[i]);
    }
    Matrix& operator=(const Matrix& m) {
        if (this != &m) {
            Matrix copy(m);            // allocate/copy before discarding old state
            swap(copy);                // old resource freed by copy's destructor
        }
        return *this;
    }
    ~Matrix() { release(rows_, size_); }
    void swap(Matrix& m) noexcept {
        std::swap(size_, m.size_);
        std::swap(rows_, m.rows_);
    }
    int size() const { return size_; }
    int& at(int i, int j) { check(i, j); return rows_[i][j]; }
    int at(int i, int j) const { check(i, j); return rows_[i][j]; }
    void print(std::ostream& os) const {
        for (int i = 0; i < size_; ++i) {
            for (int j = 0; j < size_; ++j) os << rows_[i][j] << ' ';
            os << '\n';
        }
    }
};

// [G7] Encapsulation, Student, composition, virtual inheritance, const ID policy.
class Student : virtual public Person {
    double fees_;
    Marks marks_;                       // owns raw 1D storage indirectly (composition)
    Matrix matrix_;                     // owns raw 2D storage indirectly (composition)
    static double checkedFees(double fees) {
        if (!std::isfinite(fees) || fees < 0) throw std::invalid_argument("invalid fees");
        return fees;
    }
public:
    Student() : Student(0, 18, "", 0.0) {} // non-parameterized, delegating default
    Student(int id, int age, const std::string& name, double fees = 0.0, int size = 3,
            int m1 = 0, int m2 = 0, int m3 = 0)
        : Person(age, name, id), fees_(checkedFees(fees)), marks_(m1, m2, m3), matrix_(size) {}
    Student(const Student& s)
        : Person(s), fees_(s.fees_), marks_(s.marks_), matrix_(s.matrix_) {}
    Student& operator=(const Student& s) {
        if (this != &s) {
            Marks marks(s.marks_);
            Matrix matrix(s.matrix_);   // both copies succeed before mutation
            Person::operator=(s);      // intentionally retains destination ID
            fees_ = s.fees_;
            marks_.swap(marks);
            matrix_.swap(matrix);
        }
        return *this;
    }
    void setFees(const double fees) { this->fees_ = checkedFees(fees); }
    double getFees() const { return fees_; }
    int mark(std::size_t i) const { return marks_.at(i); }
    void setMark(std::size_t i, int value) { marks_.at(i) = value; }
    int matrixSize() const { return matrix_.size(); }
    int cell(int i, int j) const { return matrix_.at(i, j); }
    void setCell(int i, int j, int value) { matrix_.at(i, j) = value; }
    void introduce() const override { std::cout << "Student " << name() << '\n'; }
    void getInfo() const override {
        printIdentity();
        std::cout << ", fees $" << fees_ << ", marks " << mark(0) << ',' << mark(1)
                  << ',' << mark(2) << ", matrix size " << matrixSize() << '\n';
        matrix_.print(std::cout);
    }
    ~Student() override { std::cout << "~Student " << id() << '\n'; }
    friend void waiveFees(Student& s, double amount);
};

class HR;
class TA;
// [G8] Teacher: protected member, overloaded setter, static members, friendship.
class Teacher : virtual public Person {
    double salary_;
    static double checkedSalary(double salary) {
        if (!std::isfinite(salary) || salary < 0) throw std::invalid_argument("invalid salary");
        return salary;
    }
protected:
    std::string dept_;                   // accessible to derived classes
    inline static int teacherCount_ = 0; // C++17 in-class definition
public:
    Teacher() : Teacher(0, "", "", 0.0) {}
    Teacher(int id, const std::string& name, const std::string& dept, double salary, int age = 0)
        : Person(age, name, id), salary_(checkedSalary(salary)), dept_(dept) { ++teacherCount_; }
    Teacher(const Teacher& t) : Person(t), salary_(t.salary_), dept_(t.dept_) { ++teacherCount_; }
    Teacher& operator=(const Teacher& t) {
        if (this != &t) {
            std::string dept = t.dept_;
            Person::operator=(t);
            dept_.swap(dept);
            salary_ = t.salary_;
        }
        return *this;
    }
    void setSalary(const double salary) { this->salary_ = checkedSalary(salary); }
    void setSalary(double salary, double discountPercent) {
        checkedSalary(salary);
        if (!(discountPercent >= 0 && discountPercent <= 100))
            throw std::invalid_argument("discount must be 0..100 percent");
        setSalary(salary * (1.0 - discountPercent / 100.0));
    }
    double getSalary() const { return salary_; }
    const std::string& department() const { return dept_; }
    static int getTeacherCount() { return teacherCount_; }
    void introduce() const override { std::cout << "Teacher " << name() << '\n'; }
    void getInfo() const override {
        printIdentity();
        std::cout << ", " << dept_ << ", salary $" << salary_
                  << ", teacher roles alive " << teacherCount_ << '\n';
    }
    ~Teacher() override { --teacherCount_; std::cout << "~Teacher " << id() << '\n'; }
    friend class HR;
    friend class TA;
    friend void revealSalary(const Teacher& t);
};

// [G9] Multilevel inheritance; most-derived constructor initializes virtual Person.
class GradStudent : public Student {
    bool doingResearch_;
public:
    GradStudent(int id, int age, const std::string& name, double fees, bool research = true)
        : Person(age, name, id), Student(id, age, name, fees), doingResearch_(research) {}
    void getInfo() const override {
        Student::getInfo();
        std::cout << "Research: " << std::boolalpha << doingResearch_ << '\n';
    }
};

// [G10] Diamond + multiple/hybrid inheritance + qualified base calls.
// Protected Teacher inheritance deliberately hides the public Teacher conversion.
class TA : public Student, protected Teacher {
    bool doingResearch_;
public:
    TA(int id, int age, const std::string& name, double fees, const std::string& dept,
       double salary, bool research = true)
        : Person(age, name, id), Student(id, age, name, fees, 3, 90, 95, 100),
          Teacher(id, name, dept, salary, age), doingResearch_(research) {}
    TA(const TA&) = default;  // copies shared virtual Person once; Teacher count updated
    TA& operator=(const TA&) = delete;  // intentional: do not assign two role bases independently
    void introduce() const override { std::cout << "TA " << name() << '\n'; }
    void getInfo() const override {
        std::cout << "===== TA info =====\n[As Student] "; Student::getInfo();
        std::cout << "[As Teacher] "; Teacher::getInfo();
        std::cout << "Research: " << std::boolalpha << doingResearch_ << '\n';
    }
    void showTeacherSalary() const {
        // Actual friend access to PRIVATE salary_, not merely calling a public getter.
        std::cout << "[Friend TA] " << salary_ << " (" << dept_ << ")\n";
    }
    bool onePersonSubobject() const {
        return static_cast<const Person*>(static_cast<const Student*>(this)) ==
               static_cast<const Person*>(static_cast<const Teacher*>(this));
    }
    ~TA() override { std::cout << "~TA " << id() << '\n'; }
};

// [G11] Friend functions and class. Friend access does not bypass invariants here.
void waiveFees(Student& s, double amount) {
    if (!std::isfinite(amount) || amount < 0 || amount > s.fees_)
        throw std::invalid_argument("invalid fee waiver");
    s.fees_ -= amount;
}
void revealSalary(const Teacher& t) {
    std::cout << "[Friend function] " << t.name() << " salary $" << t.salary_ << '\n';
}
class HR {
public:
    void raise(Teacher& t, int percent) const {
        if (percent < 0) throw std::invalid_argument("negative raise");
        t.setSalary(t.salary_ * (1.0 + percent / 100.0));
    }
};

// [G12] All access modes: tiny compile-time examples in the same domain.
struct CampusAccess { int publicCode = 1; protected: int internalCode = 2; private: [[maybe_unused]] int secret = 3; };
struct PublicAccess : public CampusAccess { int code() const { return internalCode; } };
struct ProtectedAccess : protected CampusAccess { int code() const { return publicCode + internalCode; } };
struct PrivateAccess : private CampusAccess { int code() const { return publicCode + internalCode; } };
static_assert(std::is_convertible_v<PublicAccess*, CampusAccess*>);
static_assert(!std::is_convertible_v<ProtectedAccess*, CampusAccess*>);
static_assert(!std::is_convertible_v<PrivateAccess*, CampusAccess*>);
static_assert(!std::is_convertible_v<TA*, Teacher*>);
static_assert(std::is_convertible_v<TA*, IPerson*>);
static_assert(std::is_abstract_v<IPerson>);
static_assert(!std::is_copy_assignable_v<TA>);

// [G13] RAII: raw scalar resource with copying disabled, modern exclusive ownership.
class ManualToken {
    int* ptr_;
public:
    explicit ManualToken(int val) : ptr_(new int(val)) {}
    ~ManualToken() { delete ptr_; }
    ManualToken(const ManualToken&) = delete;
    ManualToken& operator=(const ManualToken&) = delete;
    int value() const { return *ptr_; }
};
class CampusToken {
    std::unique_ptr<int> ptr_;
public:
    explicit CampusToken(int val) : ptr_(std::make_unique<int>(val)) {}
    // RAII: non-copyable; destructor releases pointee automatically.
    int value() const { return *ptr_; } // precondition: object has not been moved from
};

// [G14] Static local variables and static local objects.
int demoStaticVar() { static int count = 0; return ++count; }
const Student& demoStaticObj() {
    static const Student classRep(999, 22, "Static-Rep", 5178, 2);
    return classRep;
}

// [G15] Class relationships: owning composition, non-owning aggregation/association.
struct Course { std::string title; };
class Department {
    std::string name_;
    std::vector<Course> courses_;       // composition: owns course values
    std::vector<const Teacher*> staff_; // aggregation: borrows teachers; must outlive use
public:
    explicit Department(std::string name) : name_(std::move(name)) {}
    void addCourse(std::string title) { courses_.push_back(Course{std::move(title)}); }
    void addTeacher(const Teacher& t) { staff_.push_back(&t); }
    std::size_t courseCount() const { return courses_.size(); }
    void printStaff() const {
        for (const Teacher* t : staff_) std::cout << name_ << ": " << t->name() << '\n';
    }
};
void advise(const Teacher& teacher, const Student& student) { // temporary association
    std::cout << teacher.name() << " advises " << student.name() << '\n';
}

// [G17] Verification helpers and complete executable walkthrough.
template<class F>
void expectInvalid(F action) {
    bool caught = false;
    try { action(); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
}
void runDemo() {
    assert(Person::getPopulation() == 0 && Teacher::getTeacherCount() == 0);
    ImplicitDefault implicit;
    CourseCredits zero, three(3), four(4);
    assert(implicit.value == 0 && zero.value() == 0 && three + four == CourseCredits(7));
    std::cout << "Credits: " << three + four << '\n';
    Person p1, p2(25, "Alice", 101), p3 = p2;
    assert(Person::getPopulation() == 3 && p3.id() == p2.id());
    p1 = p2; assert(p1.id() == 0 && p1.name() == "Alice");
    assert(p2.isVoteEligible(true));
    expectInvalid([&] { p2.setAge(-1); });

    Student s1(101, 25, "Harry", 10000), s2(s1);
    s2.setFees(12000); s2.setCell(0, 0, 1); s2.setMark(0, 85);
    assert(s1.cell(0, 0) == 0 && s1.mark(0) == 0 && s1.getFees() == 10000);
    Student s3(201, 23, "Haseeb", 5000, 4);
    s3 = s2;
    assert(s3.id() == 201 && s3.name() == s2.name() && s3.matrixSize() == 3 && s3.cell(0, 0) == 1);
    Student& alias = s3; s3 = alias;      // self-assignment test
    s3.setCell(0, 0, 88); s3.setMark(0, 99);
    assert(s2.cell(0, 0) == 1 && s2.mark(0) == 85);
    Student s4; (s4 = s3) = s2;          // assignment returns Student&
    assert(s4.id() == 0 && s4.mark(0) == 85);
    waiveFees(s2, 100); assert(s2.getFees() == 11900);
    expectInvalid([&] { waiveFees(s2, 99999); });
    expectInvalid([&] { s2.setFees(-1); });
    s3.getInfo();

    Teacher t1(1, "Steve", "CSE", 100000, 45), t2(2, "Jacob", "MAE", 250000);
    t2.setSalary(250000, 20); assert(t2.getSalary() == 200000);
    t2.setSalary(200000);
    expectInvalid([&] { t2.setSalary(100, 101); });
    HR hr; hr.raise(t1, 50); assert(t1.getSalary() == 150000);
    revealSalary(t1);
    { Teacher copy(t1); assert(Teacher::getTeacherCount() == 3); }
    assert(Teacher::getTeacherCount() == 2);
    t2 = t1; assert(t2.id() == 2 && t2.getSalary() == 150000);
    const int personsBeforeFailure = Person::getPopulation();
    expectInvalid([] { Student invalid(10, 22, "Bad", 0, -1); });
    expectInvalid([] { Teacher invalid(10, "Bad", "CSE", -1); });
    assert(Person::getPopulation() == personsBeforeFailure && Teacher::getTeacherCount() == 2);
    GradStudent g1(301, 27, "MS-Harry", 18000); g1.getInfo();
    TA ta1(401, 26, "TA-John", 9000, "CSE", 60000);
    assert(ta1.onePersonSubobject() && ta1.id() == 401 && ta1.mark(2) == 100);
    ta1.getInfo(); ta1.showTeacherSalary();
    { TA copy(ta1); assert(copy.onePersonSubobject() && Teacher::getTeacherCount() == 4); }
    assert(Teacher::getTeacherCount() == 3);

    // Intentional manual deletion to demonstrate polymorphic destructor chain.
    Student* ta2 = new TA(402, 27, "TA-Niall", 7500, "MPAc", 75000, false);
    ta2->getInfo(); delete ta2;
    IPerson* ta3 = new TA(403, 27, "TA-Niall-2", 7500, "MPAc", 75000, false);
    ta3->getInfo(); delete ta3;
    assert(Teacher::getTeacherCount() == 3);
    // Modern owning polymorphic collection, no raw delete needed.
    std::vector<std::unique_ptr<IPerson>> people;
    people.push_back(std::make_unique<Student>(501, 20, "Bob"));
    people.push_back(std::make_unique<TA>(502, 22, "Charlie", 500, "CSE", 35000));
    for (const auto& p : people) {
        const IPerson& ref = *p;
        ref.introduce();                 // virtual dispatch through a base reference
    }

    // Deep copy and copy assignment of a raw 2D array.
    Matrix a(2), b(4); a.at(0, 0) = 42; b = a;
    assert(b.size() == 2 && b.at(0, 0) == 42);
    b.at(0, 0) = 9; assert(a.at(0, 0) == 42);
    expectInvalid([] { Matrix bad(-1); });
    bool boundsCaught = false;
    try { (void)b.at(-1, 0); } catch (const std::out_of_range&) { boundsCaught = true; }
    assert(boundsCaught);
    // Storage duration and scalar / array allocation examples.
    { ManualToken token(10); assert(token.value() == 10); }
    { ManualToken* token = new ManualToken(10); assert(token->value() == 10); delete token; }
    { CourseCredits* arr = new CourseCredits[3]; delete[] arr; }
    CampusToken owned(10); CampusToken transferred(std::move(owned));
    assert(transferred.value() == 10);
    auto ptr = std::make_unique<ManualToken>(20); auto next = std::move(ptr);
    assert(!ptr && next->value() == 20);
    auto shared = std::make_shared<Course>(Course{"OOP"});
    std::weak_ptr<Course> observer = shared;
    { auto second = shared; assert(shared.use_count() == 2 && observer.lock()); }
    shared.reset(); assert(observer.expired());

    PublicAccess pub; ProtectedAccess prot; PrivateAccess priv;
    assert(pub.publicCode == 1 && pub.code() == 2 && prot.code() == 3 && priv.code() == 3);
    Department dept("Computer Science"); dept.addCourse("OOP"); dept.addTeacher(t1);
    assert(dept.courseCount() == 1); dept.printStaff(); advise(t1, s1);
    assert(demoStaticVar() == 1 && demoStaticVar() == 2 && demoStaticVar() == 3);
    const Student& rep = demoStaticObj(); assert(&rep == &demoStaticObj()); rep.getInfo();
    std::cout << "Live persons before scope exit: " << Person::getPopulation() << '\n';
    std::cout << "Live teacher roles before scope exit: " << Teacher::getTeacherCount() << '\n';
}
} // namespace university

int main() {
    university::runDemo();
    assert(university::Person::getPopulation() == 1); // only static class representative
    assert(university::Teacher::getTeacherCount() == 0);
    std::cout << "All OOP assertions passed. Static representative dies at program exit.\n";
}
