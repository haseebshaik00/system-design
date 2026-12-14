# Object-Oriented Programming (OOP) in C++

> **Study Checklist & Interview Preparation Guide** · C++17 Baseline · From Fundamentals to LLD Ready
>
> Companion: [2-oops-codebook.cpp](./2-oops-codebook.cpp): a complete, executable university management system.
> Practice File: [3-oops-practice.cpp](./3-oops-practice.cpp)

## How to use this guide

1. Follow the checklist in order; check an item only when you can explain it without looking and write a small example.
2. Follow the **Codebook** links to the relevant implementation. The `[G1]`–`[G17]` labels are searchable in an editor even if local Markdown viewers do not support source-line links.
3. Run the codebook using the commands below. Read `runDemo()` last to understand the complete object lifecycle and verification assertions.
4. Complete the cumulative practice problem at the end **without consulting a solution**. It is deliberately a different domain from the codebook.

```bash
g++ -std=c++17 2-oops-codebook.cpp -o oops && ./oops
# Optional: memory/undefined-behavior checks (on a compiler with sanitizer support)
g++ -std=c++17 -g -fsanitize=address,undefined -fno-omit-frame-pointer 2-oops-codebook.cpp -o oops-sanitized && ./oops-sanitized
```

The examples in this guide are short, independent excerpts, not one translation unit. Intentionally invalid snippets are labeled; the codebook itself is valid C++17. Assume relevant standard headers and `std::` qualification where shown. The full code uses standard headers, not the nonportable `<bits/stdc++.h>`.

<a id="roadmap"></a>
## Study Roadmap & Checklist

### [1. Object](#1)

- [ ] [1.1. Object definition](#1-1)
- [ ] [1.2. Object creation and initialization](#1-2)

### [2. Class](#2)

- [ ] [2.1. Class definition and declaration](#2-1)
- [ ] [2.2. Data members (attributes)](#2-2)
- [ ] [2.3. Member functions (methods)](#2-3)
- [ ] [2.4. Access specifiers / modifiers](#2-4)
    - [ ] [2.4.1. Public](#2-4-1)
    - [ ] [2.4.2. Private](#2-4-2)
    - [ ] [2.4.3. Protected](#2-4-3)
- [ ] [2.5. Getters and setters](#2-5)

### [3. Core Class and Object Concepts](#3)

- [ ] [3.1. Constructors](#3-1)
    - [ ] [3.1.1. Constructor definition and characteristics](#3-1-1)
    - [ ] [3.1.2. Default constructor](#3-1-2)
    - [ ] [3.1.3. Non-parameterized constructor](#3-1-3)
    - [ ] [3.1.4. Parameterized constructor](#3-1-4)
    - [ ] [3.1.5. Compiler-generated constructor](#3-1-5)
    - [ ] [3.1.6. Explicitly defaulted constructor (`= default`)](#3-1-6)
- [ ] [3.2. `this` Pointer](#3-2)
    - [ ] [3.2.1. Understanding the `this` pointer](#3-2-1)
    - [ ] [3.2.2. Accessing current object's members using `this`](#3-2-2)
- [ ] [3.3. Constants and Initialization](#3-3)
    - [ ] [3.3.1. Constant data members](#3-3-1)
    - [ ] [3.3.2. Constructor member initializer list](#3-3-2)
    - [ ] [3.3.3. Constant parameters](#3-3-3)
    - [ ] [3.3.4. Constant member functions](#3-3-4)
- [ ] [3.4. Object Copying](#3-4)
    - [ ] [3.4.1. Copy constructor](#3-4-1)
    - [ ] [3.4.2. Copy assignment operator](#3-4-2)
    - [ ] [3.4.3. Copy constructor vs. copy assignment operator](#3-4-3)
    - [ ] [3.4.4. Shallow copy](#3-4-4)
    - [ ] [3.4.5. Deep copy](#3-4-5)
    - [ ] [3.4.6. Shallow copy vs. deep copy](#3-4-6)
- [ ] [3.5. Destructors](#3-5)
    - [ ] [3.5.1. Destructor definition and characteristics](#3-5-1)
    - [ ] [3.5.2. Compiler-generated destructor](#3-5-2)
    - [ ] [3.5.3. Automatic vs. dynamic object allocation](#3-5-3)
    - [ ] [3.5.4. Destructors with dynamically allocated memory](#3-5-4)
    - [ ] [3.5.5. Destructors with dynamically allocated 2D arrays](#3-5-5)
    - [ ] [3.5.6. Smart pointers (`unique_ptr`) and RAII](#3-5-6)
    - [ ] [3.5.7. Constructor vs. destructor](#3-5-7)

### [4. Four Pillars of Object-Oriented Programming](#4)

- [ ] [4.1. Encapsulation](#4-1)
    - [ ] [4.1.1. Encapsulation](#4-1-1)
    - [ ] [4.1.2. Data hiding](#4-1-2)
    - [ ] [4.1.3. Encapsulation using access specifiers](#4-1-3)
    - [ ] [4.1.4. Encapsulation using controlled getters and setters](#4-1-4)
    - [ ] [4.1.5. Encapsulation vs. data hiding](#4-1-5)
- [ ] [4.2. Inheritance](#4-2)
    - [ ] [4.2.1. Inheritance definition and characteristics](#4-2-1)
    - [ ] [4.2.2. Base class and derived class](#4-2-2)
    - [ ] [4.2.3. Types of inheritance](#4-2-3)
        - [ ] [4.2.3.1. Single inheritance](#4-2-3-1)
        - [ ] [4.2.3.2. Multilevel inheritance](#4-2-3-2)
        - [ ] [4.2.3.3. Multiple inheritance](#4-2-3-3)
        - [ ] [4.2.3.4. Hierarchical inheritance](#4-2-3-4)
        - [ ] [4.2.3.5. Hybrid inheritance](#4-2-3-5)
    - [ ] [4.2.4. Modes of inheritance](#4-2-4)
        - [ ] [4.2.4.1. Public inheritance](#4-2-4-1)
        - [ ] [4.2.4.2. Protected inheritance](#4-2-4-2)
        - [ ] [4.2.4.3. Private inheritance](#4-2-4-3)
    - [ ] [4.2.5. Constructors in inheritance](#4-2-5)
    - [ ] [4.2.6. Destructors in inheritance](#4-2-6)
    - [ ] [4.2.7. Constructor and destructor execution order](#4-2-7)
- [ ] [4.3. Polymorphism](#4-3)
    - [ ] [4.3.1. Polymorphism definition and characteristics](#4-3-1)
    - [ ] [4.3.2. Compile-time polymorphism (static polymorphism)](#4-3-2)
        - [ ] [4.3.2.1. Constructor overloading](#4-3-2-1)
        - [ ] [4.3.2.2. Function overloading](#4-3-2-2)
        - [ ] [4.3.2.3. Operator overloading](#4-3-2-3)
    - [ ] [4.3.3. Run-time polymorphism (dynamic polymorphism)](#4-3-3)
        - [ ] [4.3.3.1. Function overriding](#4-3-3-1)
        - [ ] [4.3.3.2. Virtual functions](#4-3-3-2)
        - [ ] [4.3.3.3. Virtual destructors](#4-3-3-3)
    - [ ] [4.3.4. Function overloading vs. function overriding](#4-3-4)
    - [ ] [4.3.5. Compile-time vs. run-time polymorphism](#4-3-5)
- [ ] [4.4. Abstraction](#4-4)
    - [ ] [4.4.1. Abstraction definition and characteristics](#4-4-1)
    - [ ] [4.4.2. Abstraction using access specifiers](#4-4-2)
    - [ ] [4.4.3. Abstraction using functions](#4-4-3)
    - [ ] [4.4.4. Pure virtual functions](#4-4-4)
    - [ ] [4.4.5. Abstract classes](#4-4-5)
    - [ ] [4.4.6. Interfaces using abstract classes](#4-4-6)
    - [ ] [4.4.7. Encapsulation vs. data hiding vs. abstraction](#4-4-7)

### [5. Static Keyword](#5)

- [ ] [5.1. Static local variables (inside functions)](#5-1)
- [ ] [5.2. Static data members (inside classes)](#5-2)
- [ ] [5.3. Static member functions (inside classes)](#5-3)
- [ ] [5.4. Static objects](#5-4)

### [6. Friend Keyword](#6)

- [ ] [6.1. Friend functions](#6-1)
- [ ] [6.2. Friend classes](#6-2)

### [7. Object Relationships & Design Principles (Additional Interview Module)](#7)

- [ ] [7.1. Association, aggregation, composition and inheritance](#7-1)
- [ ] [7.2. Composition over inheritance](#7-2)
- [ ] [7.3. SOLID principles (LLD interview bridge)](#7-3)

### [8. Codebook Map & Interview Revision](#8)

- [ ] [Review the codebook map and interview questions](#8)

### [9. Cumulative OOP Practice Problem — Smart Library Management System](#9)

- [ ] [Complete the cumulative practice problem](#9)

---

<a id="1"></a>
## 1. Object

<a id="1-1"></a>
### 1.1. Object definition

An **object** is an instance of a type with its own lifetime and state. In OOP, it combines state (data), behavior (operations), and identity (a distinct instance). It can model a real-world entity such as a student or an abstract entity such as a matrix. C++ also has objects of non-class types, such as an `int`.

`Teacher t1(1, "Steve", "CSE", 100000);` creates one `Teacher` object; another teacher with the same values is still a separate object. A class describes the type; the object is an instance of that type.

<a id="1-2"></a>
### 1.2. Object creation and initialization

```cpp
Person p1;                     // default initialization: calls default constructor
Person p2(25, "Alice", 101);  // direct initialization
Person p3{25, "Alice", 101};  // list initialization; rejects narrowing
Person p4 = p2;                // copy initialization; copy constructor here
Person* p5 = new Person(25, "Alice", 101);
delete p5;                     // manual lifetime management
// Preferred for dynamic ownership:
auto p6 = std::make_unique<Person>(25, "Alice", 101);
```

`Person p();` declares a function returning `Person`, not an object (most vexing parse); write `Person p;` or `Person p{};`. Initialization creates the object's initial state; assignment modifies an existing object. The `=` token in a declaration does not mean assignment.

**Codebook:** [G1](./2-oops-codebook.cpp#L20), [G3](./2-oops-codebook.cpp#L50), [G17](./2-oops-codebook.cpp#L380).

<a id="2"></a>
## 2. Class

<a id="2-1"></a>
### 2.1. Class definition and declaration

A **class** is a user-defined type / blueprint that describes an object's data and behavior, not literally a collection of objects. It may define data members, member functions, constructors, destructors, access specifiers, getters/setters, static members, friends, virtual functions and overloaded operators.

```cpp
class Teacher;                // forward declaration: incomplete type
class CourseCredits {
private:
    int credits_ = 0;
public:
    CourseCredits() = default;
    explicit CourseCredits(int credits) : credits_(credits) {}
    int value() const { return credits_; }
};                           // semicolon required
```

A forward declaration allows pointers/references and certain declarations before a full definition; creating an object by value requires the complete type. Methods can be declared inside a class and defined outside with `ClassName::method`, preserving the declaration's qualifiers (`const`, etc.). `struct` and `class` have the same class capabilities; `struct` defaults to public members and public inheritance, `class` to private members and private inheritance.

<a id="2-2"></a>
### 2.2. Data members (attributes)

Data members (attributes, fields, properties) store state: `id_`, `name_`, `fees_`, `salary_`. Non-static members belong to each object; static data members are shared by the class. Each object has its own non-static subobjects, while member function code is not copied into every object. Class object size can also include padding and implementation-specific dispatch data.

<a id="2-3"></a>
### 2.3. Member functions (methods)

Methods operate on object state, e.g. `setFees()`, `getInfo()`, `getSalary()`. Non-static methods have an implicit `this` pointer; static methods do not. A method can be declared in the class and defined separately:

```cpp
class Account {
    double balance_ = 0;
public:
    double balance() const;
};
double Account::balance() const { return balance_; }
```

<a id="2-4"></a>
### 2.4. Access specifiers / modifiers

Control which code is permitted to access members. They enforce compile-time access rules, not encryption or security isolation.

| Access | Own class | Friends | Derived class | Unrelated external code |
|---|---|---|---|---|
| `public` | Yes | Yes | Yes | Yes |
| `private` | Yes | Yes | No direct access | No |
| `protected` | Yes | Yes | Yes, subject to protected-access rules | No |

<a id="2-4-1"></a>
#### 2.4.1. Public

Public members form the externally accessible API, e.g. `Student::getFees()`. Public access may become more restrictive under protected/private inheritance (section 4.2.4).

<a id="2-4-2"></a>
#### 2.4.2. Private

Private members are accessible to the declaring class and its friends. A derived class still contains the base's private state as part of its base subobject, but cannot access it directly. It can use accessible base methods.

<a id="2-4-3"></a>
#### 2.4.3. Protected

Protected members are also accessible to derived classes. A derived member cannot access a base's protected member through an arbitrary `Base&` merely because it inherits from `Base`; access through an object must satisfy the derived-type rule. In the codebook, `Teacher::dept_` is protected while `salary_` is private; TA can use `dept_` and accesses private salary only because of explicit friendship.

<a id="2-5"></a>
### 2.5. Getters and setters

A getter reads state; a setter changes it under the class's rules. They are not mandatory for every field. Expose meaningful operations (e.g. `deposit`, `waiveFees`) instead of unconstrained mutation. Returning a mutable reference to private state can defeat encapsulation.

```cpp
void Student::setFees(const double fees) {
    this->fees_ = checkedFees(fees); // rejects negative/non-finite fees
}
double Student::getFees() const { return fees_; }
```

**Codebook:** [G3](./2-oops-codebook.cpp#L50), [G7](./2-oops-codebook.cpp#L173), [G8](./2-oops-codebook.cpp#L220), [G12](./2-oops-codebook.cpp#L323).

---

<a id="3"></a>
## 3. Core Class and Object Concepts

<a id="3-1"></a>
### 3.1. Constructors

<a id="3-1-1"></a>
#### 3.1.1. Constructor definition and characteristics

A constructor is a special member function invoked during initialization of an object. Its name matches the class; it has no return type (not even `void`); it may accept parameters and be overloaded; it cannot be virtual or static. Constructors initialize bases/members before executing the body. If construction throws, already-constructed subobjects are destroyed, but the incomplete object's own destructor is not called.

Parameters are declarations (`int age`); arguments are supplied values (`25`). Use constructors to establish valid invariants rather than requiring a separate mandatory initialization call.

<a id="3-1-2"></a>
#### 3.1.2. Default constructor

A default constructor can be called without supplying arguments. It either has no parameters or has defaults for every required parameter (ordinary non-variadic cases below). Its classification depends on the declaration, not the invocation.

```cpp
class A {
public:
    A(int x = 0) {} // both default and parameterized
};
A a;                // x = 0
A b(10);            // same constructor, x = 10
```

**Ambiguity trap:** If a class declares `A() {}` and `A(int x = 0) {}`, then `A a;` is ambiguous. Also, `A(int x = 0)` and `A(int x)` cannot be separate overloads: default arguments are not part of the signature. Pick one valid design instead.

<a id="3-1-3"></a>
#### 3.1.3. Non-parameterized constructor

Accepts no parameters: `A() {}`. Every non-parameterized constructor is a default constructor, but not every default constructor is non-parameterized. In the codebook, `Student()` delegates to a parameterized constructor.

<a id="3-1-4"></a>
#### 3.1.4. Parameterized constructor

Accepts one or more parameters. It can be a default constructor if all its parameters have default arguments.

| Constructor (consider independently) | Default | Non-parameterized | Parameterized |
|---|---|---|---|
| `A()` | Yes | Yes | No |
| `A(int x)` | No | No | Yes |
| `A(int x = 0)` | Yes | No | Yes |
| `A(int x, int y)` | No | No | Yes |
| `A(int x, int y = 0)` | No | No | Yes |
| `A(int x = 0, int y = 0)` | Yes | No | Yes |

Non-parameterized and parameterized are mutually exclusive; default and parameterized are not. Constructor overloading is further covered in section 4.3.2.1.

<a id="3-1-5"></a>
#### 3.1.5. Compiler-generated constructor

If no constructor or constructor template is user-declared, the compiler implicitly declares a default constructor (which may be deleted if a member/base cannot be default-constructed). It initializes bases and members according to their initialization rules; it does **not** universally zero primitive members.

```cpp
struct A { int x; };
A a;      // x is indeterminate: do not read it
A b{};    // x is zero for this aggregate
struct B { int x = 0; }; // safer default member initializer
B c;      // x == 0
```

Declaring a parameterized or copy constructor suppresses the implicitly declared default constructor. The term compiler-generated can also apply to copy constructors under their own rules.

<a id="3-1-6"></a>
#### 3.1.6. Explicitly defaulted constructor (`= default`)

```cpp
class A {
    int x = 0;
public:
    A() = default;
    explicit A(int val) : x(val) {}
};
A a;
A b(10);
```

`= default` requests the compiler's implementation; it may be defined as deleted if construction is impossible. `A() {}` is a user-provided empty body and is not identical to `A() = default` for triviality and some value-initialization behavior. `explicit` prevents unintended implicit conversions (e.g. `A a = 10;` is invalid with this constructor). `Student() : Student(0, 18, "", 0.0) {}` delegates to another constructor of the same class to avoid repeating initialization. A delegating constructor cannot also initialize other members in its initializer list.

**Codebook:** [G1](./2-oops-codebook.cpp#L20), [G3](./2-oops-codebook.cpp#L50), [G7](./2-oops-codebook.cpp#L173), [G8](./2-oops-codebook.cpp#L220).

<a id="3-2"></a>
### 3.2. `this` Pointer

<a id="3-2-1"></a>
#### 3.2.1. Understanding the `this` pointer

`this` is the implicit pointer to the current object in non-static member functions. In an ordinary non-const method of `Teacher`, its expression type is `Teacher*`; in a const method, `const Teacher*`. Static functions have no current object and no `this`. You cannot reassign `this`.

<a id="3-2-2"></a>
#### 3.2.2. Accessing current object's members using `this`

```cpp
void setSalary(double salary) { this->salary = salary; }
// this->salary is equivalent to (*this).salary
```

Use `this->` to distinguish a member from a same-named parameter. `*this` refers to the current object; returning `*this` from an assignment operator returning `Student&` allows chained assignments. Comparing `this == &other` detects self-assignment. The codebook uses trailing underscores on private data members to reduce shadowing.

**Codebook:** [G3](./2-oops-codebook.cpp#L50), [G7](./2-oops-codebook.cpp#L173), [G8](./2-oops-codebook.cpp#L220).

<a id="3-3"></a>
### 3.3. Constants and Initialization

<a id="3-3-1"></a>
#### 3.3.1. Constant data members

`const int id_` is initialized once per object and cannot later be reassigned. Initialize it in the member initializer list or use a suitable default member initializer. A const identity may make implicitly generated copy/move assignment deleted; choose a deliberate policy: delete assignment, retain the destination identity, or make identity mutable if that matches the domain. The codebook retains the destination ID when assigning mutable state and copies the source ID during copy construction (teaching example, not a unique-ID registry).

<a id="3-3-2"></a>
#### 3.3.2. Constructor member initializer list

```cpp
Person(int age, const std::string& name, int id = 0)
    : id_(id), age_(age), name_(name) { /* validation */ }
```

Initializes rather than default-constructing and subsequently assigning members. Required for reference members, const members lacking a suitable default initializer, and bases/members without a usable default constructor. Initializer lists can call base constructors and member constructors.

**Actual order:** virtual bases (most-derived object), direct bases in declaration order, non-static data members in declaration order, then constructor body. Writing initializers in a different textual order does not change it. Keep initializer-list order consistent with member declarations. References must refer to live objects; reference members cannot be reseated.

<a id="3-3-3"></a>
#### 3.3.3. Constant parameters

`void setFees(const double fees)` prevents modifying the local parameter inside the function; top-level `const` on by-value parameters does not change the function type and cannot distinguish overloads. `const std::string& name` avoids copying a string and prevents modification through that reference. Cheap scalar types are normally passed by value. Distinguish `const int* p` (pointer to const int) from `int* const p` (const pointer to int).

<a id="3-3-4"></a>
#### 3.3.4. Constant member functions

`double getFees() const` promises not to modify ordinary non-static members through `this`. Const objects/references can call const methods, but generally not non-const methods. Exceptions include `mutable` members, static state, and objects accessed through pointer members (const is not transitive). A const function can perform I/O, as `getInfo() const` does. Const and non-const member overloads are legal (`Matrix::at`). A returned reference is only valid while the referred object remains alive and is not invalidated.

**Codebook:** [G3](./2-oops-codebook.cpp#L50), [G5](./2-oops-codebook.cpp#L117), [G7](./2-oops-codebook.cpp#L173), [G9](./2-oops-codebook.cpp#L266).

<a id="3-4"></a>
### 3.4. Object Copying

<a id="3-4-1"></a>
#### 3.4.1. Copy constructor

Initializes a new object from an existing object, conventionally `ClassName(const ClassName& other)`. Using a reference avoids recursively copying the argument and `const` permits copying const objects. The implicitly defined copy constructor copies base/member subobjects according to their copy semantics. It may be deleted if a member cannot be copied.

```cpp
Student s1(101, 25, "Harry", 10000);
Student s2(s1);    // copy constructor
Student s3 = s1;  // also copy constructor (initialization)
```

`Student` copies its `Marks` and `Matrix` members; they allocate and copy owned arrays. `Person` copies values including the string, not a dangerous shallow raw pointer. Copying a `std::string` or `std::vector` gives independent value semantics.

<a id="3-4-2"></a>
#### 3.4.2. Copy assignment operator

Updates an already-existing object. The conventional signature is `T& operator=(const T& other)`. Return `*this` to support chaining. Protect self-assignment and release/replace owned resources correctly. It can run repeatedly during one object's lifetime.

```cpp
Matrix& Matrix::operator=(const Matrix& m) {
    if (this != &m) {
        Matrix copy(m); // allocate and copy before altering destination
        swap(copy);     // old allocation now belongs to temporary
    }
    return *this;
} // temporary's destructor releases old memory
```

This is a copy-and-swap variant: allocation failure leaves the destination unchanged (strong exception guarantee). `Student::operator=` similarly prepares new marks/matrix, copies mutable person state, preserves its immutable ID, then swaps resources. Unlike the original code, it does not delete an old matrix before successful replacement allocation. If two sizes differ, the copied replacement has the correct size. Copy assignment of a virtual-inheritance hierarchy requires care: a shared virtual base should not be repeatedly assigned through independent role bases; TA assignment is intentionally deleted in the codebook.

<a id="3-4-3"></a>
#### 3.4.3. Copy constructor vs. copy assignment operator

| Property | Copy constructor | Copy assignment |
|---|---|---|
| When | Initialization of new object | Existing object receives new state |
| Example | `Student s2(s1);` or `Student s2 = s1;` | `s3 = s2;` |
| Typical signature | `T(const T&)` | `T& operator=(const T&)` |
| Old resources | None for new object | May require releasing/replacing |
| Const members | Can initialize | Cannot reassign |
| Frequency | One construction per lifetime (copy may be elided) | Any number |

<a id="3-4-4"></a>
#### 3.4.4. Shallow copy

Copies member values without independently duplicating the pointed-to resource. For a raw pointer, this copies the address. It is safe for some non-owning pointers, but normally unsafe when both copies believe they own the same allocation.

```cpp
struct View { int* ptr; }; // non-owning; caller owns the int
int x = 5;
View a{&x}; View b = a;
*b.ptr = 9; // a and b observe the same x
```

If an owning class uses this behavior and both destructors `delete` the same pointer, double deletion is undefined behavior. If one object releases memory, the other pointer dangles. Do not run such an unsafe example.

<a id="3-4-5"></a>
#### 3.4.5. Deep copy

Allocates independent storage and copies resource contents, not just addresses. For the codebook's raw 1D `Marks`, a new array of three integers is allocated. For the raw 2D `Matrix`, each row is allocated separately and all `n*n` cells are copied. Modifying a copy cannot modify the original. A square matrix copy costs Θ(n²) time and Θ(n²) additional owned storage (including Θ(n) row pointers); a raw pointer copy is Θ(1) for that pointer.

```cpp
Student s2 = s1;
s2.setCell(0, 0, 99);
s2.setMark(0, 85);
// s1's cells and marks remain unchanged
```

<a id="3-4-6"></a>
#### 3.4.6. Shallow copy vs. deep copy

| Aspect | Shallow raw pointer copy | Deep resource copy |
|---|---|---|
| Address | Same | Independent allocation |
| Mutations | Shared pointee | Independent |
| Ownership | Must be explicitly non-owning/shared | Separate ownership |
| Cost | Usually O(1) per pointer | O(number of copied elements) |
| Typical danger | Dangling pointer / double delete | Allocation failure if not handled |

Compiler-generated memberwise copy is not universally shallow; the result depends on each member type. `shared_ptr` copies deliberately share ownership, whereas `vector` copies elements. If owning raw pointers, implement the Rule of Three (destructor, copy constructor and copy assignment operator) or explicitly delete copying.

**Codebook:** [G3](./2-oops-codebook.cpp#L50), [G4](./2-oops-codebook.cpp#L94), [G5](./2-oops-codebook.cpp#L117), [G7](./2-oops-codebook.cpp#L173), [G17](./2-oops-codebook.cpp#L380).

<a id="3-5"></a>
### 3.5. Destructors

<a id="3-5-1"></a>
#### 3.5.1. Destructor definition and characteristics

A destructor is a special member function automatically invoked during object destruction. It releases owned resources: dynamic memory, files, sockets, database connections, locks, etc. Syntax `~ClassName()`; no return type, no parameters, no parameter-based overloads, can be virtual but not static. Destructors should not allow exceptions to escape. In ordinary C++17 classes there is one destructor. Objects fully constructed in a scope are destroyed in reverse construction order; inherited objects are destroyed derived-to-base. Destruction occurs at scope exit, through `delete`, on normal termination for static objects, or when an owning RAII object releases its managed resource.

```cpp
struct A {
    A() { std::cout << "Constructor called\n"; }
    ~A() { std::cout << "Destructor called\n"; }
};
{ A a; } // Constructor called, then Destructor called
```

<a id="3-5-2"></a>
#### 3.5.2. Compiler-generated destructor

If no destructor is user-declared, one is implicitly declared; `~A() = default;` explicitly requests the compiler implementation. It destroys member objects and base subobjects, including RAII containers and smart pointers. It does not infer ownership of a raw pointer and delete its pointee. A compiler-provided derived destructor is virtual if the base destructor is virtual. A destructor may be deleted if a required subobject destructor cannot be accessed or is deleted.

<a id="3-5-3"></a>
#### 3.5.3. Automatic vs. dynamic object allocation

```cpp
{ Person p(25, "Alice"); }     // automatic storage, destroyed at scope exit
Person* p = new Person(25, "Alice"); // dynamic storage
delete p;                    // invokes destructor, then deallocates storage
CourseCredits* arr = new CourseCredits[10];
delete[] arr;                  // destroys elements and deallocates array
```

| Aspect | Automatic object | Owning raw pointer (`new`) | Owning smart pointer |
|---|---|---|---|
| Typical object location | Stack | Heap | Heap |
| Destruction | Scope exit | Matching `delete`/`delete[]` | Ownership ends |
| Explicit delete | No | Yes, or transfer ownership | No |
| Exception cleanup | Automatic | Programmer responsibility | RAII |
| Leak risk | Low for object itself | High | Lower, not impossible |

C++ formally specifies storage duration, not a physical stack/heap layout. Static storage duration lasts for the program; thread storage duration is another category (`thread_local`). A raw pointer variable can be automatic while its pointee has dynamic storage duration. Scope exit destroys the pointer variable, not its pointee. Match `new` with `delete`, `new[]` with `delete[]`; mismatch, double delete and use-after-free are undefined behavior. `delete nullptr` is safe. A destructor and deallocation are distinct: the destructor releases owned resources, while a delete-expression also deallocates the object's storage. Do not manually call a destructor on a normal local object and then allow it to be destroyed again.

<a id="3-5-4"></a>
#### 3.5.4. Destructors with dynamically allocated memory

```cpp
class A {
    int* ptr;
public:
    explicit A(int val) : ptr(new int(val)) {}
    ~A() { delete ptr; }
    A(const A&) = delete;
    A& operator=(const A&) = delete;
};
A* obj = new A(10);
delete obj;
```

Flow: allocate object storage → constructor allocates internal int → `delete obj` invokes `~A()` → `delete ptr` frees internal int → object storage is deallocated. For arrays, `Marks` uses `new int[3]` and `delete[] data_`; it implements deep copying. If construction throws after acquiring a raw resource, the incomplete object's destructor is not called, so guard the acquisition or use RAII members. Setting a pointer to `nullptr` after deletion can help prevent reuse of that pointer but does not fix other dangling aliases.

<a id="3-5-5"></a>
#### 3.5.5. Destructors with dynamically allocated 2D arrays

For a row-based square matrix, `int** rows = new int*[n]{};` allocates pointers, then `rows[i] = new int[n]{}` allocates each row. Initialize cells as `rows[i][j] = i + j` in the constructor. Deallocate rows first, then the array of row pointers:

```cpp
for (int i = 0; i < n; ++i) delete[] rows[i];
delete[] rows;
```

The codebook handles partial allocation failure using null-initialized row pointers and cleanup in a `catch (...)` block, rethrowing afterward. It also validates size, bounds-checks access, implements copy-and-swap assignment. Do not delete the outer pointer first; that loses access to the rows. A flat `std::vector<int>` indexed by `i*n+j` or a nested vector is usually preferable in production.

<a id="3-5-6"></a>
#### 3.5.6. Smart pointers (`unique_ptr`) and RAII

**RAII = Resource Acquisition Is Initialization.** Tie resource ownership to an object's lifetime: acquire during initialization, release automatically when its owner is destroyed, including stack unwinding after exceptions. RAII is a principle, not just smart pointers; `std::string`, `std::vector`, `std::fstream` and `std::lock_guard` also embody it.

```cpp
class CampusToken {
    std::unique_ptr<int> ptr_;
public:
    explicit CampusToken(int value) : ptr_(std::make_unique<int>(value)) {}
}; // no custom destructor needed

auto obj = std::make_unique<Person>(25, "Alice", 101);
auto owner = std::move(obj); // exclusive ownership transfers; obj is null
```

| Aspect | Raw pointer | `unique_ptr` |
|---|---|---|
| Ownership | Not expressed by type | Exclusive |
| Copy | Copies address | Deleted |
| Move | Address copied, source not automatically cleared | Transfers ownership, source empty |
| Deletion | Explicit when owning | Automatic |
| Exception-safe cleanup | Not inherently | RAII |

`shared_ptr<T>` expresses shared ownership; last strong owner destroys the managed object. `weak_ptr<T>` observes a shared object without extending its lifetime; call `lock()` to acquire a temporary strong reference if alive. Cyclic `shared_ptr` ownership can leak; break non-owning back edges using `weak_ptr`. Never construct independent owning smart pointers from the same raw pointer. Prefer `make_unique` for exclusive ownership and `make_shared` for intended shared ownership. Non-owning raw pointers/references are still useful when lifetimes are guaranteed.

<a id="3-5-7"></a>
#### 3.5.7. Constructor vs. destructor

| Property | Constructor | Destructor |
|---|---|---|
| Purpose | Initialize/acquire | Destroy/release |
| Syntax | `T(...)` | `~T()` |
| Parameters | Allowed | None |
| Return type | None | None |
| Overloading by parameter | Yes | No |
| Virtual | No | Yes |
| Static | No | No |
| Compiler-generated | Under applicable conditions | If not user-declared, subject to deletion rules |
| Execution | Base → Derived | Derived → Base |

A polymorphic base through which deletion is intended must have an accessible virtual destructor (section 4.3.3.3). The alternative for a non-owning polymorphic base is often a protected non-virtual destructor that disallows external deletion through it. The pure virtual destructor in `IPerson` must still be defined.

**Codebook:** [G2](./2-oops-codebook.cpp#L41), [G4](./2-oops-codebook.cpp#L94), [G5](./2-oops-codebook.cpp#L117), [G13](./2-oops-codebook.cpp#L336), [G17](./2-oops-codebook.cpp#L380).

---

<a id="4"></a>
## 4. Four Pillars of Object-Oriented Programming

<a id="4-1"></a>
### 4.1. Encapsulation

<a id="4-1-1"></a>
#### 4.1.1. Encapsulation

Bundling data members and methods that operate on them into a single unit (class), while controlling access to internal state and protecting invariants. It is about organizing state/behavior and controlling modification, not simply making everything private.

<a id="4-1-2"></a>
#### 4.1.2. Data hiding

Restrict direct access to internal data so callers cannot unintentionally read/change it outside the class API. Implement using private/protected access, subject to friendship and inheritance. It is a mechanism that supports encapsulation, not a synonym and not a security boundary.

<a id="4-1-3"></a>
#### 4.1.3. Encapsulation using access specifiers

```cpp
class Car {
private:
    int speed = 0; // data hiding
    void igniteEngine() { std::cout << "Engine ignited\n"; }
public:
    Car() = default;
    void setSpeed(int s) { if (s >= 0) speed = s; }
    int getSpeed() const { return speed; }
    void start() { igniteEngine(); std::cout << "Car started\n"; }
};
```

`Car` bundles speed and behavior; private speed hides state; `setSpeed` protects its invariant; `start()` abstracts ignition. In the university codebook, `Student` bundles fees, marks, matrix and controlled methods. Access control does not by itself guarantee well-designed invariants.

<a id="4-1-4"></a>
#### 4.1.4. Encapsulation using controlled getters and setters

`Student::setFees` rejects negative/non-finite input; `Teacher::setSalary` similarly validates. `Student::setCell` calls a bounds-checked matrix method rather than exposing raw pointers. A getter/setter pair for every field is not required; use domain-specific operations, read-only getters and invariant-preserving access where appropriate.

<a id="4-1-5"></a>
#### 4.1.5. Encapsulation vs. data hiding

Encapsulation = bundle state and behavior + control access. Data hiding = restrict direct access to state. A class can bundle state and behavior while exposing all its fields; that is weak encapsulation with little data hiding. Abstraction instead focuses on the externally useful operation (4.4).

**Codebook:** [G7](./2-oops-codebook.cpp#L173), [G8](./2-oops-codebook.cpp#L220).

<a id="4-2"></a>
### 4.2. Inheritance

<a id="4-2-1"></a>
#### 4.2.1. Inheritance definition and characteristics

Inheritance lets a derived class contain a base class subobject and reuse/extend accessible members and behavior. Public inheritance generally models an **IS-A** relationship with substitutability; private/protected inheritance are implementation relationships and restrict conversions. Base private state exists but cannot be directly accessed by derived code. Constructors/destructors are special; base subobjects are constructed/destroyed separately, and constructors can be made available using `using Base::Base` under specific rules.

<a id="4-2-2"></a>
#### 4.2.2. Base class and derived class

```cpp
class Person : public IPerson { /* implements interface */ };
class Student : virtual public Person { /* student behavior */ };
class GradStudent : public Student { /* research behavior */ };
```

`Person` is a base of `Student`; `Student` is derived from `Person` and a base of `GradStudent`. C++ allows multiple direct bases, and base/derived status is relative to the relationship.

<a id="4-2-3"></a>
#### 4.2.3. Types of inheritance

The following patterns describe the shape of the inheritance graph, not access modes. Arrow here means “base → derived.”

<a id="4-2-3-1"></a>
##### 4.2.3.1. Single inheritance

One direct base for one derived class: `IPerson → Person`.

<a id="4-2-3-2"></a>
##### 4.2.3.2. Multilevel inheritance

A chain of inheritance: `Person → Student → GradStudent`.

<a id="4-2-3-3"></a>
##### 4.2.3.3. Multiple inheritance

One derived class has more than one direct base: `class TA : public Student, protected Teacher`. Identically named members may need qualification (`Student::getInfo()`).

<a id="4-2-3-4"></a>
##### 4.2.3.4. Hierarchical inheritance

Multiple derived classes share a base type: `Person → Student` and `Person → Teacher`. They are distinct objects unless combined using a diamond relationship.

<a id="4-2-3-5"></a>
##### 4.2.3.5. Hybrid inheritance

Combination of patterns, e.g. hierarchical + multiple + multilevel inheritance in the university system.

```text
                  IPerson (abstract)
                       |
                     Person
             virtual /     \ virtual
                Student    Teacher
                 /   \      / (protected)
       GradStudent    \    /
                        TA
```

**Diamond problem:** without virtual inheritance, `TA` has two `Person` subobjects, causing duplicate identity and ambiguous conversion to `Person*`/`IPerson*`. With `class Student : virtual public Person` and `class Teacher : virtual public Person`, one shared virtual `Person` base exists in a TA. The most-derived constructor (`TA` or `GradStudent`) must initialize the virtual base; intermediate initializers for that virtual base are ignored in that construction. `TA` overrides both virtual methods because otherwise two conflicting final overriders would exist. `virtual` inheritance solves shared base identity, not every name ambiguity. It differs from virtual functions.

The first old program used `Person` as the virtual base and public Teacher inheritance; the second used `IPerson` as the virtual base and protected Teacher inheritance, with duplicate role state. The codebook combines them into a shared concrete `Person` plus abstract `IPerson` and keeps protected Teacher inheritance to demonstrate access modes. Changing that base to public would expose `TA* → Teacher*` conversion.

<a id="4-2-4"></a>
#### 4.2.4. Modes of inheritance

| Base member | Public inheritance | Protected inheritance | Private inheritance |
|---|---|---|---|
| Public | Public | Protected | Private |
| Protected | Protected | Protected | Private |
| Private | Not directly accessible | Not directly accessible | Not directly accessible |

<a id="4-2-4-1"></a>
##### 4.2.4.1. Public inheritance

`class Derived : public Base {};` — public API remains public and an accessible, unambiguous derived-to-base conversion is available externally. Typical IS-A relation.

<a id="4-2-4-2"></a>
##### 4.2.4.2. Protected inheritance

`class Derived : protected Base {};` — base public/protected members become protected within Derived; unrelated external callers cannot implicitly convert `Derived*` to `Base*` along this path. Further derived classes can use the accessible base interface. `TA` uses protected `Teacher` inheritance but public `Student` inheritance, so `TA*` can be converted to `IPerson*` via the public path to the shared base.

<a id="4-2-4-3"></a>
##### 4.2.4.3. Private inheritance

`class Derived : private Base {};` — inherited public/protected members become private in Derived; external conversion is inaccessible and further derived classes cannot directly use that private base interface. Usually prefer composition for implementation reuse.

<a id="4-2-5"></a>
#### 4.2.5. Constructors in inheritance

Use initializer lists to choose the appropriate base constructor. For virtual inheritance, the most-derived constructor initializes virtual bases, including when copy-constructing a most-derived object. A derived constructor cannot initialize ordinary non-static base members directly; it must call the base constructor or access allowed methods after initialization.

```cpp
GradStudent(int id, int age, const std::string& name, double fees, bool research)
    : Person(age, name, id), Student(id, age, name, fees), doingResearch_(research) {}
```

<a id="4-2-6"></a>
#### 4.2.6. Destructors in inheritance

Derived destructor body runs first, then derived members in reverse declaration order, then direct nonvirtual bases in reverse construction order, then virtual bases for the most-derived object. Base resources are cleaned up by base destructors, not by duplicating cleanup in derived classes. Polymorphic deletion requires an appropriate virtual base destructor.

<a id="4-2-7"></a>
#### 4.2.7. Constructor and destructor execution order

For a `TA` object (simplifying away member object constructors):

```text
Construct: IPerson → Person → Student → Teacher → TA
Destroy:   TA → Teacher → Student → Person → IPerson
```

Virtual base `Person` is constructed once; `IPerson`, its ordinary base, is constructed before `Person` completes. Direct bases follow declaration order (`Student`, then `Teacher`) regardless of initializer text. Member construction follows declaration order, destruction reverses it. The codebook logs `~TA`, `~Teacher`, `~Student`, `~Person`; the defaulted `IPerson` destructor is silent.

**Codebook:** [G2](./2-oops-codebook.cpp#L41), [G3](./2-oops-codebook.cpp#L50), [G7](./2-oops-codebook.cpp#L173), [G9](./2-oops-codebook.cpp#L266), [G10](./2-oops-codebook.cpp#L278), [G12](./2-oops-codebook.cpp#L323).

<a id="4-3"></a>
### 4.3. Polymorphism

<a id="4-3-1"></a>
#### 4.3.1. Polymorphism definition and characteristics

Polymorphism means “many forms”: a common operation or interface behaves differently depending on the type or context. C++ supports compile-time (static) selection such as overload resolution and templates, and run-time (dynamic) dispatch through virtual functions. These can coexist: overload resolution first selects a signature using static types, then virtual dispatch selects the final overrider if the selected function is virtual.

<a id="4-3-2"></a>
#### 4.3.2. Compile-time polymorphism (static polymorphism)

Compiler chooses the operation based on static types and viable candidates. It does not rely on the dynamic type of an object. Overloads can differ in parameter count/types/order and, for non-static members, cv/ref qualifiers; return type alone is insufficient. Default argument values and top-level const on value parameters do not distinguish signatures. Templates also provide compile-time polymorphism (e.g. `template<class T> T maxOf(T a, T b)`); instantiation resolves operations for each type.

<a id="4-3-2-1"></a>
##### 4.3.2.1. Constructor overloading

Multiple constructors with distinct parameter lists, e.g. `Teacher()` and `Teacher(int id, const std::string& name, const std::string& dept, double salary, int age = 0)`. Compiler selects one based on supplied arguments. Avoid ambiguous zero-argument calls (section 3.1).

<a id="4-3-2-2"></a>
##### 4.3.2.2. Function overloading

```cpp
void setSalary(double salary);
void setSalary(double salary, double discountPercent);
// t.setSalary(250000, 20) means 20% discount => 200000
```

Same name in a scope, distinct valid parameter signatures. The compiler considers exact matches, conversions and other overload-resolution rules. Default arguments can create ambiguity. `int f(int); double f(int);` is invalid as two overloads. Const/non-const member overloads are possible, e.g. `int& at(int i, int j)` versus `int at(int i, int j) const`.

<a id="4-3-2-3"></a>
##### 4.3.2.3. Operator overloading

Define meaningful operator behavior for user-defined types. `CourseCredits::operator+` creates a new value, `operator==` compares, and `operator<<` streams the value. `Student::operator=` updates an existing object.

```cpp
CourseCredits operator+(const CourseCredits& rhs) const {
    return CourseCredits(credits_ + rhs.credits_);
}
CourseCredits a(3), b(4);
std::cout << a + b; // 7; neither operand modified
```

At least one operand of an overloaded operator must have class or enum type. You cannot change operator precedence, associativity or arity, or invent new operators. Operators such as `.` and `::` cannot be overloaded. In C++17 `=`, `[]`, `()` and `->` must be non-static members; stream insertion is commonly a non-member (possibly friend). Overloading `&&`/`||` does not preserve built-in short-circuit behavior. Keep operators consistent with their conventional meaning.

<a id="4-3-3"></a>
#### 4.3.3. Run-time polymorphism (dynamic polymorphism)

A virtual call selects behavior according to the object's dynamic type, typically through a base pointer/reference:

```cpp
std::unique_ptr<IPerson> p = std::make_unique<TA>(401, 26, "John", 9000, "CSE", 60000);
p->getInfo(); // TA::getInfo; virtual dispatch through IPerson
const IPerson& ref = *p;
ref.introduce(); // TA::introduce
```

A base pointer alone is not dynamic polymorphism: the selected operation must be virtual and the call must not suppress virtual dispatch. Ordinary non-virtual calls use static type. Calls on a concrete object can also be virtual in language semantics (compiler may know the target and devirtualize). No heap allocation is required: a reference to an automatic derived object works.

<a id="4-3-3-1"></a>
##### 4.3.3.1. Function overriding

A derived member overrides a base **virtual** member when the required name, parameter types and cv/ref qualifiers match. Return type must be identical or validly covariant (a suitable pointer/reference to a derived class). Exception specification must be compatible. Use `override` to make the compiler diagnose mistakes; omitting it does not stop a valid override. A base virtual remains virtual in further derived classes. A non-virtual base member with the same name is hidden, not dynamically overridden.

```cpp
struct Base { virtual void info() const {} };
struct Derived : Base {
    void info() const override {} // correct
    // void info() override {}    // INVALID: missing const
};
```

<a id="4-3-3-2"></a>
##### 4.3.3.2. Virtual functions

A virtual member may provide a default implementation and derived classes may override it. A base can be concrete if it has no unresolved pure virtuals. Use `virtual` at the first declaration, `override` in every derived declaration; repeating `virtual` is valid but redundant. Pure virtual functions are covered in 4.4.4.

```cpp
struct Base { virtual void show() { std::cout << "Base"; } };
struct Derived : Base { void show() override { std::cout << "Derived"; } };
Derived d;
Base& b = d;
b.show();       // Derived
b.Base::show(); // Base; qualified call suppresses virtual dispatch
```

Qualified calls `Student::getInfo()` and `Teacher::getInfo()` allow `TA::getInfo()` to reuse both base implementations without recursion. During construction/destruction, virtual calls dispatch only within the class currently being constructed/destroyed, not a more-derived class that is not alive as a complete object. Avoid relying on derived overrides in base constructors/destructors. Static functions and constructors cannot be virtual.

<a id="4-3-3-3"></a>
##### 4.3.3.3. Virtual destructors

If a derived object is destroyed using ordinary `delete` through a base pointer, the base destructor must be virtual; otherwise behavior is undefined in C++17.

```cpp
struct Base { virtual ~Base() = default; };
struct Derived : Base { ~Derived() override { std::cout << "Derived\n"; } };
Base* p = new Derived();
delete p; // Derived destructor, then Base destructor
```

`Student* ta2 = new TA(...)` and `IPerson* ta3 = new TA(...)` both demonstrate this in the codebook; the modern owning collection uses `unique_ptr<IPerson>` and also relies on proper polymorphic destruction. A derived destructor may use `override = default` or be compiler-generated. Constructors cannot be virtual. A virtual destructor alone does not mean every method is virtual.

<a id="4-3-4"></a>
#### 4.3.4. Function overloading vs. function overriding

| Aspect | Overloading | Overriding |
|---|---|---|
| Meaning | Same name, distinct valid signatures | Replace base virtual behavior |
| Inheritance required | No | Yes |
| Parameters | Differ (or valid cv/ref overload) | Match required signature |
| Return type | Alone cannot distinguish overloads | Same or covariant |
| `virtual` required | No | Yes, in base |
| Selection | Compile time | Virtual dispatch at run time |

<a id="4-3-5"></a>
#### 4.3.5. Compile-time vs. run-time polymorphism

| Aspect | Compile-time | Run-time |
|---|---|---|
| Also called | Static / early binding | Dynamic / late binding |
| Mechanisms | Overloads, operators, templates | Virtual functions, overrides |
| Selection | Static type, compile time | Dynamic type, virtual dispatch |
| Inheritance | Not necessarily | Typically via a base interface |
| Trade-off | Often optimizable, less dynamic | Flexible substitution, possible indirect call |

Dynamic polymorphism does not require a `new` expression; dynamic dispatch is conceptually separate from dynamic memory allocation.

**Codebook:** [G1](./2-oops-codebook.cpp#L20), [G2](./2-oops-codebook.cpp#L41), [G8](./2-oops-codebook.cpp#L220), [G10](./2-oops-codebook.cpp#L278), [G17](./2-oops-codebook.cpp#L380).

<a id="4-4"></a>
### 4.4. Abstraction

<a id="4-4-1"></a>
#### 4.4.1. Abstraction definition and characteristics

Expose essential functionality while hiding unnecessary implementation details. Focus on **what** the object can do, not **how** it does it. It reduces coupling and lets implementation change behind stable contracts.

<a id="4-4-2"></a>
#### 4.4.2. Abstraction using access specifiers

Private helper methods and internal representation support an abstract public API. In `Car`, callers cannot call `igniteEngine()` directly; they use `start()`. Access specifiers alone are not abstraction: a good abstraction exposes meaningful domain operations.

<a id="4-4-3"></a>
#### 4.4.3. Abstraction using functions

A function hides implementation steps behind its signature and documented contract. `Student::setCell()` delegates to `Matrix::at()`; callers do not need to know whether storage is row-based or contiguous. Likewise, `Car::start()` hides ignition details. Abstraction does not require inheritance or a pure virtual function.

<a id="4-4-4"></a>
#### 4.4.4. Pure virtual functions

Declared using `= 0`: `virtual void getInfo() const = 0;`. A class is abstract if a virtual function has a pure final overrider. A concrete derived class must have a non-pure final overrider for every inherited pure virtual function; an intermediate derived class can remain abstract or inherit an existing concrete override. A pure virtual function **can** have an out-of-class definition, though it remains pure and does not make the class concrete. A pure virtual destructor **must** have a definition because derived destruction invokes it.

| Property | Ordinary virtual | Pure virtual |
|---|---|---|
| Declaration | `virtual void f();` | `virtual void f() = 0;` |
| Implementation | Typically has body | May have separate body; destructor must |
| Derived override | Optional | Required eventually for concrete class, unless inherited concrete override |
| Base instantiation | Possible if otherwise concrete | Abstract if pure final overrider remains |

<a id="4-4-5"></a>
#### 4.4.5. Abstract classes

An abstract class cannot be instantiated as a complete object, but can be used via pointers/references and as a base subobject. It may contain constructors, state, concrete methods, ordinary virtual functions, pure virtual functions and a destructor. Base constructors are called when constructing a concrete derived object. `IPerson p;` is invalid; `IPerson& p = student;` is valid.

<a id="4-4-6"></a>
#### 4.4.6. Interfaces using abstract classes

C++ has no separate `interface` keyword. A common convention is an abstract class containing public pure virtual operations, no unnecessary instance state, and a virtual destructor:

```cpp
class IPerson {
public:
    virtual void introduce() const = 0;
    virtual void getInfo() const = 0;
    virtual ~IPerson() = 0;
};
IPerson::~IPerson() = default;
// Alternative in class: virtual ~IPerson() = default; // non-pure virtual
```

The non-pure destructor alternative still leaves the class abstract because `getInfo()`/`introduce()` are pure. This separates client code from implementations (`Person`, `Student`, `Teacher`, `TA`). A stateful abstract base can additionally provide reusable implementation. Clients should depend on the contract rather than concrete classes where substitution is intended.

<a id="4-4-7"></a>
#### 4.4.7. Encapsulation vs. data hiding vs. abstraction

| Concept | Main focus | Car example | University example |
|---|---|---|---|
| Encapsulation | Bundle behavior/state and control access | `Car` with valid speed operations | `Student` with validated fees and matrix methods |
| Data hiding | Restrict direct state access | Private `speed` | Private `fees_`, `salary_` |
| Abstraction | Expose essential operations, hide complexity | `start()` | `IPerson::getInfo()` or `setCell()` |

Interview answer: encapsulation concerns how state and behavior are organized and protected; data hiding restricts direct access; abstraction concerns what functionality is exposed and what implementation details callers need not know. They complement one another, but are not identical.

**Codebook:** [G2](./2-oops-codebook.cpp#L41), [G3](./2-oops-codebook.cpp#L50), [G7](./2-oops-codebook.cpp#L173), [G10](./2-oops-codebook.cpp#L278).

---

<a id="5"></a>
## 5. Static Keyword

<a id="5-1"></a>
### 5.1. Static local variables (inside functions)

```cpp
int demoStaticVar() { static int count = 0; return ++count; }
// successive calls return 1, 2, 3
```

Block scope, static storage duration. Initialization occurs once; dynamic initialization of a function-local static happens when control first passes its declaration (thread-safe since C++11). It retains state between calls and is not recreated each time. Thread-safe initialization does **not** make later modifications such as `++count` thread-safe. Ordinary local variables normally have automatic storage duration.

<a id="5-2"></a>
### 5.2. Static data members (inside classes)

One member shared by instances of a class (rather than one per object). Traditional definition:

```cpp
class Person {
    static int population_;
public:
    static int getPopulation() { return population_; }
};
int Person::population_ = 0; // one out-of-class definition
```

C++17 alternative: `inline static int teacherCount_ = 0;` inside `Teacher`; no separate definition. Static data is not part of each object's non-static member storage. Count semantics must be clear: the codebook tracks live `Person` subobjects and live `Teacher` roles (including TAs); increment all successful construction paths, including copies; decrement on destruction. Assignment must not change the live count. A virtual Person base contributes one count per TA. These counters are single-threaded teaching examples, not synchronized production counters.

<a id="5-3"></a>
### 5.3. Static member functions (inside classes)

`Teacher::getTeacherCount()` belongs to the class and can be called without an object. It has no `this`; it can access static members directly and non-static members through an explicitly supplied object/reference with appropriate access. Cannot be virtual or const-qualified. Access control still applies. Prefer the class-qualified call rather than calling a static function on an instance.

<a id="5-4"></a>
### 5.4. Static objects

```cpp
const Student& demoStaticObj() {
    static const Student classRep(999, 22, "Static-Rep", 5178, 2);
    return classRep;
}
```

The function-local static object is constructed once, keeps its identity and state between calls, and is destroyed at normal program termination if initialized. Its storage duration is static, not automatic. It can implement long-lived caches, loggers, or a function-local singleton; do not infer that every static object is a Singleton design pattern. Be aware of lifetime/order dependencies between static objects, especially across translation units. Codebook calls this function twice and checks the same address; the representative survives `runDemo()` and is destroyed after `main()` exits.

A namespace-scope `static` variable/function can additionally express internal linkage (not the same concept as a static class member). Static lifetime, scope and linkage are distinct concepts.

**Codebook:** [G3](./2-oops-codebook.cpp#L50), [G8](./2-oops-codebook.cpp#L220), [G14](./2-oops-codebook.cpp#L354), [G17](./2-oops-codebook.cpp#L380).

---

<a id="6"></a>
## 6. Friend Keyword

<a id="6-1"></a>
### 6.1. Friend functions

A friend declaration grants a specified non-member function (or member of another class) access to private/protected members. A non-member friend is not a member of the granting class and has no `this` for that class. Friendship is declared in the class being accessed; it is not automatically reciprocal, transitive or inherited, and the public/private location of the friend declaration does not change the grant.

```cpp
class Student {
    double fees_ = 10000;
    friend void waiveFees(Student& s, double amount);
};
void waiveFees(Student& s, double amount) {
    if (amount >= 0 && amount <= s.fees_) s.fees_ -= amount;
}
```

`revealSalary(const Teacher&)` reads a private salary. Stream insertion (`operator<<`) can also be a friend. Use friendship narrowly; it relaxes access restrictions and therefore should preserve invariants. The codebook's waiver rejects invalid values rather than allowing negative fees.

<a id="6-2"></a>
### 6.2. Friend classes

`friend class HR;` inside `Teacher` allows HR member functions to access Teacher private/protected members. In the codebook, `HR::raise()` reads `salary_` and calls the validated setter; `TA::showTeacherSalary()` demonstrates actual direct private access granted by `friend class TA;`. Merely using a public getter does not demonstrate friendship. Friendship does not make private members public, and HR's friends or derived classes do not automatically receive this grant.

**Codebook:** [G1](./2-oops-codebook.cpp#L20), [G7](./2-oops-codebook.cpp#L173), [G8](./2-oops-codebook.cpp#L220), [G10](./2-oops-codebook.cpp#L278), [G11](./2-oops-codebook.cpp#L306).

---

<a id="7"></a>
## 7. Object Relationships & Design Principles (additional interview module)

<a id="7-1"></a>
### 7.1. Association, aggregation, composition and inheritance

| Relationship | Meaning | Lifetime/ownership | Example |
|---|---|---|---|
| Association | Knows/uses another object | No ownership implied | `advise(Teacher&, Student&)` (const refs in code) |
| Aggregation | Whole–part, weak association | Part may exist independently | Department borrows Teacher pointers |
| Composition | Strong whole–part / HAS-A | Whole owns part (often value or unique_ptr) | Student owns Marks and Matrix; Department owns Courses |
| Public inheritance | IS-A, substitutable behavior | Base subobject belongs to derived | GradStudent is a Student |

These are modeling relationships; C++ pointer syntax alone does not prove ownership. A non-owning reference or raw pointer requires a valid external lifetime. Aggregation is modeled by borrowing teachers in `Department`; they must outlive accesses through the department. Composition by value naturally handles lifetime; unique ownership is another representation.

<a id="7-2"></a>
### 7.2. Composition over inheritance

Prefer composition for reuse when a class is not genuinely substitutable for the base. Inheritance exposes base contracts and couples classes to base behavior; composition delegates through a focused interface and allows independent changes. Public inheritance is appropriate for a genuine behavioral IS-A relationship. Multiple inheritance of interfaces can be useful, but stateful diamonds add complexity. The university diamond is intentionally pedagogical: in a production role-based system, one Person composed with student/teacher roles might be simpler and avoid identity duplication. Do not confuse “can reuse code” with “should inherit.”

<a id="7-3"></a>
### 7.3. SOLID principles (LLD interview bridge)

| Principle | Practical meaning |
|---|---|
| S — Single Responsibility | One coherent reason to change; separate academic storage from identity/payroll logic |
| O — Open/Closed | Extend behavior via interfaces/strategies without repeatedly editing stable client logic |
| L — Liskov Substitution | A derived object must honor the observable contract of its public base, including invariants |
| I — Interface Segregation | Keep interfaces focused; clients should not depend on operations they do not need |
| D — Dependency Inversion | High-level logic depends on abstractions, not concrete low-level implementations |

The codebook's `IPerson` enables interface-based client code; `Matrix` and `Marks` separate resource-management concerns from `Student`. SOLID is a design lens, not an excuse to introduce an interface for every class. It does not prescribe a particular language feature. Learn the trade-offs; design patterns and broader system design are separate study areas.

**Codebook:** [G7](./2-oops-codebook.cpp#L173), [G10](./2-oops-codebook.cpp#L278), [G15](./2-oops-codebook.cpp#L361), [G17](./2-oops-codebook.cpp#L380).

---

<a id="8"></a>
## 8. Codebook Map & Interview Revision

### 8.1. How the executable fits together

| Codebook marker | Implementation | Concepts to observe |
|---|---|---|
| [G1](./2-oops-codebook.cpp#L20) | `ImplicitDefault`, `CourseCredits` | Default/explicit constructor, operator overloading, friend stream insertion |
| [G2](./2-oops-codebook.cpp#L41) | `IPerson` | Interface, pure virtual destructor definition |
| [G3](./2-oops-codebook.cpp#L50) | `Person` | Identity, const, static live count, default arguments, copy policy |
| [G4](./2-oops-codebook.cpp#L94) | `Marks` | Raw 1D array, Rule of Three |
| [G5](./2-oops-codebook.cpp#L117) | `Matrix` | Raw 2D array, deep copy, Rule of Three, exception safety |
| [G7](./2-oops-codebook.cpp#L173) | `Student` | Encapsulation, composed resources, deep copy, immutable ID |
| [G8](./2-oops-codebook.cpp#L220) | `Teacher` | Protected members, overloaded setter, static count |
| [G9](./2-oops-codebook.cpp#L266) | `GradStudent` | Multilevel/virtual-base initialization |
| [G10](./2-oops-codebook.cpp#L278) | `TA` | Hybrid/diamond inheritance, protected base, virtual overrides |
| [G11](./2-oops-codebook.cpp#L306) | `waiveFees`, `revealSalary`, `HR` | Friends, validation |
| [G12](./2-oops-codebook.cpp#L323) | Campus access classes | All inheritance modes; compile-time checks |
| [G13](./2-oops-codebook.cpp#L336) | `ManualToken`, `CampusToken` | Raw scalar, deleted copy, exclusive ownership |
| [G14](./2-oops-codebook.cpp#L354) | Static demo functions | Persistent local variables/objects |
| [G15](./2-oops-codebook.cpp#L361) | `Department`, `Course`, `advise` | Composition, aggregation, association |
| [G17](./2-oops-codebook.cpp#L380) | `runDemo`, `main` | End-to-end assertions, allocation/deletion, smart pointers, counts |

### 8.2. High-frequency interview questions (rapid revision)

| Question | Answer to articulate in your own words |
|---|---|
| Can a default constructor accept parameters? | Yes, if callable with no arguments. |
| Can constructors be virtual? | No; virtual dispatch depends on object construction/type. Use a factory or virtual clone for related use cases. |
| Can two methods differ only in return type? | Not as overloads. Virtual covariance is a separate rule. |
| Does a compiler-generated copy always shallow-copy? | No; it copies members according to their own semantics. Raw pointers copy addresses. |
| Why `const T&` in copy constructors? | Avoid copying the parameter recursively; accept const sources. |
| Why return `T&` from assignment? | Conventional assignment semantics, chaining, no extra copy. |
| What if a class owns memory through raw pointers? | Define/delete appropriate copy operations and destructor, or use RAII members. |
| Does `delete` equal a destructor call? | No. A delete-expression normally invokes destruction and then deallocates storage. |
| Does a pointer going out of scope delete its pointee? | Raw pointer: no. Owning smart pointer: according to its ownership contract. |
| Why virtual destructor? | Safe destruction of a derived object via an owning base pointer. |
| Can a pure virtual function have a body? | Yes, separately defined; a pure virtual destructor must have one. |
| Can an abstract class have state or constructors? | Yes, as a base subobject. |
| Is a virtual base the same as a virtual method? | No: shared base subobject vs dynamic function dispatch. |
| What is the diamond problem? | Duplicate base subobjects/ambiguous conversion; virtual inheritance shares the base. |
| Is a const method completely side-effect-free? | No: mutable/static data, pointees and I/O may still change. |
| Can a static method access instance data? | Through an explicit object; not via an implicit this. |
| Is friendship inherited or reciprocal? | No, neither; it is also not transitive. |
| Does `std::move` actually move? | No, it casts; the selected operation determines behavior. |
| When should composition replace inheritance? | When modeling HAS-A/reuse rather than substitutable IS-A. |

### 8.3. Corrections and consolidation decisions from the four source files

This section makes the changes auditable. The two original notes and implementations were merged by concept rather than copied verbatim, so duplicated material and commented-out variants are now explained once with examples. No original OOP topic was intentionally dropped.

| Source issue or variation | Resolution in these two files |
|---|---|
| Both `Student()` and a constructor with defaults for every argument; example `A(int=0)` alongside `A(int)` | Explain ambiguity/redeclaration; keep a delegating `Student()` and a parameterized constructor requiring ID, age and name. |
| Compiler default constructor described as doing nothing | Explain base/member initialization and indeterminate primitive values. |
| `this->x` equivalence written incorrectly | Use `(*this).x`. |
| Person copy described as shallow despite value-type members | Distinguish value/memberwise copy and raw-pointer shallow copy. |
| Person copy failed to increment population; Teacher copies could similarly break counts | Count all construction paths, decrement once per destruction, assert expected counts. |
| TA overwrote `marks` with a new allocation, leaking the first array | Initialize marks once through Student; encapsulate raw arrays in resource-owning classes. |
| Student assignment only copied marks in one version; another deleted matrix before replacement | Copy mutable state, retain immutable destination ID, allocate/copy before replacing old resources. |
| Raw 2D allocation could leak on partial failure | Null-initialize row pointers, clean partial allocations, rethrow; use RAII composition. |
| Two different inheritance graphs and Teacher access modes | Combine `IPerson → Person` with shared virtual Person, public Student and protected Teacher; explain public Teacher alternative. |
| TA's friendship demonstration called only a public getter | Make salary private, demonstrate actual direct friend access; keep department protected. |
| Salary discount formula was ambiguous/incorrect | Explicit percent contract: `salary * (1 - percent/100.0)`. |
| Fee waiver could produce negative fees | Validate inputs and reject invalid fees/waivers. |
| `doingResearch` parameter ignored in TA | Store and display the research flag. |
| Pure virtual said to have no implementation; overriding said to always have identical return types | Explain separate pure virtual definitions and covariant return types. |
| `override` used in an out-of-class destructor definition in a notes snippet | Put `override` only on the member declaration/in-class definition. |
| Static object lifetime described without distinguishing first-use initialization | Explain first-use initialization for function-local static objects. |
| `0001`/`0002` IDs and `<bits/stdc++.h>` | Use decimal IDs and portable standard headers; leading-zero integer literals can be octal. |
| `isVoteEligible(hasSSN)` example | Retained strictly as a toy const-function predicate, not a real-world legal eligibility rule. |
| Old public raw pointer/state access | Private resources with controlled methods; examples show why raw access can violate invariants. |
| Raw 1D vs raw 2D storage, `introduce` vs `getInfo`, raw vs smart pointer demonstrations | Preserve both forms and both virtual methods in the same executable. |

Scope: This is an OOP-focused C++17 interview guide, not an exhaustive C++ language reference or all of LLD. The codebook intentionally uses raw memory in isolated teaching classes; production implementations should generally favor standard containers and clear ownership. The university identity/counter/salary examples are pedagogical, not a production university or payroll system.

---

<a id="9"></a>
## 9. Cumulative OOP Practice Problem — Smart Library Management System

**One project. One growing codebase. No solution provided.** Build the same system incrementally across all stages. Keep earlier features working, extend `main()` with tests after each stage, and refactor when needed instead of restarting or writing unrelated standalone programs. You may keep everything in one `.cpp` initially; split into headers/source files later if desired. Use C++17 and standard headers. Do not copy the university implementation verbatim.

### Stage 1 — Objects, classes and constructors

1. How will you model a library member with an immutable member ID, name, age, and membership status? Create several members as objects. What should be private, public and protected?
2. Can you implement a `Member` class with a constructor callable without arguments through defaults, and a distinct parameterized constructor? Can you add a separate zero-parameter constructor only after refactoring away ambiguity? Demonstrate both valid forms in the evolving project (not simultaneously ambiguous ones).
3. How will you add a small `LoanPolicy` or `MembershipCredits` value type with compiler-generated/defaulted constructors and an `explicit` one-argument constructor? Can you explain the effect of removing `explicit`?
4. Can you demonstrate initializer lists, const data members, const parameters, const-reference parameters, const getters, and `this` for a shadowed name? Which fields must be initialized before the body?
5. How will you validate membership data without exposing unrestricted setters? Can invalid ages, identifiers or balances be rejected consistently?

### Stage 2 — Ownership, copying, destructors and RAII

6. Add a borrowing-history resource to the same `Member` model. Can you implement a raw dynamically allocated 1D array for recent borrowing counts and a raw dynamically allocated 2D square array for monthly genre statistics, initially filled with deterministic values? How will you make invalid dimensions/indices fail safely?
7. How will you implement deep copy construction and copy assignment of those resources, including copying different-sized matrices and self-assignment? Can you preserve the destination's immutable member ID on assignment and return a reference for chaining? Explain how a shallow raw pointer copy would break ownership, without executing undefined behavior.
8. How will you release the rows, row-pointer array and 1D array, including when a row allocation fails partway through construction? Can you demonstrate a destructor running for a local member, a manually allocated member and an array of suitable objects? Which deallocation form is correct for each?
9. Add an exclusive library access token using `unique_ptr`. Can you make a raw owning alternative noncopyable with `= delete`, then demonstrate why the RAII version needs no manual cleanup? How will you safely transfer ownership using `std::move`?
10. Can you give both raw resource classes Rule-of-Three semantics?
11. Can you introduce a shared digital catalog resource with `shared_ptr` and a non-owning observer with `weak_ptr`? Demonstrate expiration after the last owner releases it. How would you avoid an ownership cycle?

### Stage 3 — Encapsulation, inheritance and the diamond

12. Introduce an abstract `ILibraryUser` contract and make `Member` implement it. What operations should callers see without knowing the concrete implementation? Include a pure virtual operation and a virtual destructor (try a pure virtual destructor with a definition).
13. Extend the system with `Borrower`, `Librarian`, `ResearchBorrower`, and `LibraryAssistant`. Can you demonstrate single, multilevel, hierarchical, multiple and hybrid inheritance within this same hierarchy?
14. A `LibraryAssistant` is both a `Borrower` and a `Librarian`. Can you ensure it has exactly one shared `Member` identity? Which classes should use virtual inheritance, and which constructor initializes the virtual base?
15. Can `LibraryAssistant` publicly expose its Borrower interface while using Librarian as a protected base? Add a private-inheritance library implementation adapter or policy to demonstrate the third access mode. Which public/protected members remain accessible, and which implicit conversions are allowed? How would public Librarian inheritance change the interface?
16. Add constructor/destructor logs. Can you predict and verify the construction/destruction order for a LibraryAssistant, including the virtual base and composed resources? How will you handle copying and assignment in the diamond without accidentally assigning shared state twice?

### Stage 4 — Polymorphism and abstraction

17. Can each concrete role override `introduce()` and `displayInfo()` through the common interface? Can the assistant display both role descriptions through explicitly qualified base calls without recursion?
18. Add overloaded borrowing-limit or fine-calculation methods with different signatures and overload a meaningful operator (`+`, `==`, or `<<`) on your credit/fine value type. Can you explain why return-type-only overloads are invalid?
19. Can you use `override` throughout the hierarchy? Demonstrate a safe compile-time diagnostic for a mismatched override by keeping the failing variant commented out.
20. Can you store different roles in a single `vector<unique_ptr<ILibraryUser>>` and invoke their virtual methods? Also demonstrate manual deletion through an appropriate base pointer once, then return to RAII. Does every destructor in the derived-to-base chain run?
21. What would happen with virtual calls from a base constructor/destructor?
22. Can you identify the precise encapsulation, data hiding and abstraction boundaries in your project? Which operations should be public, and which implementation details should be private?

### Stage 5 — Static members, friends and design

23. Track live member objects and live librarian roles using static data members. Use one traditional out-of-class definition and one C++17 inline static definition. Can the counts remain correct after default construction, copying, derived construction, exceptions and destruction?
24. Add a static member function returning a count, a function-local static variable counting borrowing requests, and a static library representative object. Can you verify that repeated calls return the same representative and that it survives ordinary scope exit?
25. Can a friend function waive a member's fine while respecting invariants? Can a friend `LibraryAdmin` class adjust private librarian compensation, and can you demonstrate actual access to a private member rather than using only a public getter? What does friendship not imply?
26. Add a `Library` owning books/catalog entries through composition, referencing independently living members through aggregation, and a temporary borrowing association between a member and book. Which objects own resources and which borrow them? How are borrowed references prevented from dangling?
27. Could your stateful role hierarchy be redesigned using composition without changing the public user contract? Explain where each SOLID principle applies and where adding extra interfaces would be unnecessary.

### Stage 6 — Integration and interview self-test

28. Build one end-to-end scenario: register members and librarians, add books, create an assistant with one identity, record borrowing history, copy and reassign histories, adjust a fine through a friend, dispatch role behavior through the common interface, transfer a token, and release all dynamic resources. Can it run without interactive input?
29. Add assertions for independent copies (1D and 2D), resize-on-assignment, unchanged destination ID, self-assignment, rejected invalid input, exactly one shared base, valid/inaccessible base conversions, destructor order, count accuracy, dynamic dispatch, and shared-resource expiration. Can you explain what each assertion proves?
30. Can you compile with strict warnings and run the executable under AddressSanitizer/UndefinedBehaviorSanitizer where available? Can you account for the lifetime of every allocation and borrowed reference? Are all earlier features still passing?
31. Without opening this guide, can you give a five-minute architecture walkthrough, draw the class diagram, explain why you used virtual inheritance and RAII, and discuss one alternative design using composition? Can you derive the time/space costs of deep copy and justify your design decisions?

**Practice completion criteria:** one coherent working codebase; all six stages completed; no intentional undefined behavior; no leaked resources in tested paths; assertions pass; ability to explain all checklist topics aloud. There is no solution or starter implementation for this exercise in either file.

[Return to study roadmap](#roadmap)
