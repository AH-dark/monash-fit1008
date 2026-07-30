# C++ Starter Pack Cheatsheet

This cheatsheet summarises the main C++ syntax and concepts I may need throughout the unit. The examples use modern C++ conventions where appropriate.

- **Name:** Haoran Qin
- **Student ID:** 36606936

## 1. Basic Program Structure

A C++ program normally starts with library imports and contains a `main` function.

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    return 0;
}
```

* `#include` makes library functionality available.
* Program execution begins in `main`.
* Returning `0` indicates that the program completed successfully.
* `std::` identifies names from the C++ standard library.

## 2. Comments

Comments explain code and are ignored by the compiler.

```cpp
// This is a single-line comment.

/*
This is a
multi-line comment.
*/
```

## 3. Variables

A variable is declared by writing its type followed by its name.

```cpp
int age;
double price;
bool completed;
char grade;
```

A variable can be initialised when it is declared.

```cpp
int age = 20;
double price = 12.50;
bool completed = false;
char grade = 'A';
```

Brace initialisation can also be used:

```cpp
int count{10};
double average{82.5};
```

Brace initialisation helps prevent some unintended type conversions.

## 4. Common Variable Types

| Type          | Purpose                          | Example                                |
| - | -- | -- |
| `int`         | Whole numbers                    | `int count = 10;`                      |
| `long long`   | Larger whole numbers             | `long long population = 8000000000LL;` |
| `float`       | Single-precision decimal numbers | `float temperature = 22.5F;`           |
| `double`      | Double-precision decimal numbers | `double price = 19.99;`                |
| `bool`        | `true` or `false`                | `bool active = true;`                  |
| `char`        | A single character               | `char grade = 'A';`                    |
| `std::string` | A sequence of characters         | `std::string name = "Alex";`           |

Strings require the `<string>` library:

```cpp
#include <string>

std::string message = "Hello";
```

## 5. Constants

A constant cannot be changed after it is initialised.

```cpp
const double pi = 3.1415926535;
const int maximumSize = 100;
```

`constexpr` can be used for values that can be evaluated at compile time.

```cpp
constexpr int daysPerWeek = 7;
```

## 6. Type Inference with `auto`

`auto` allows the compiler to infer a variable's type from its initial value.

```cpp
auto count = 10;          // int
auto price = 9.99;        // double
auto name = std::string{"Alex"};
```

`auto` can improve readability when the type is obvious or very long, but it should not hide important type information.

## 7. Arithmetic Operators

```cpp
int a = 10;
int b = 3;

int sum = a + b;          // 13
int difference = a - b;   // 7
int product = a * b;      // 30
int quotient = a / b;     // 3
int remainder = a % b;    // 1
```

Integer division removes the fractional part:

```cpp
int result = 5 / 2;       // 2
```

At least one operand must be a floating-point value to get a decimal result:

```cpp
double result = 5.0 / 2.0; // 2.5
```

## 8. Assignment Operators

```cpp
int value = 10;

value += 5;  // value = value + 5
value -= 2;  // value = value - 2
value *= 3;  // value = value * 3
value /= 2;  // value = value / 2
value %= 4;  // value = value % 4
```

Increment and decrement operators change a value by one.

```cpp
value++;
value--;
```

## 9. Comparison Operators

Comparison operators produce a Boolean result.

```cpp
a == b;  // Equal to
a != b;  // Not equal to
a < b;   // Less than
a <= b;  // Less than or equal to
a > b;   // Greater than
a >= b;  // Greater than or equal to
```

`=` performs assignment, while `==` performs comparison.

## 10. Logical Operators

```cpp
bool result1 = conditionA && conditionB; // Both must be true
bool result2 = conditionA || conditionB; // At least one must be true
bool result3 = !conditionA;              // Reverse the Boolean value
```

Example:

```cpp
if (age >= 18 && hasPermission) {
    std::cout << "Access granted\n";
}
```

## 11. Printing Output

`std::cout` prints output to the terminal.

```cpp
#include <iostream>

std::cout << "Hello\n";
std::cout << "Value: " << value << '\n';
```

Multiple values can be printed in one statement:

```cpp
std::cout << "Name: " << name << ", age: " << age << '\n';
```

`'\n'` adds a newline.

## 12. Reading Input

`std::cin` reads formatted input from the user.

```cpp
int age;
std::cin >> age;
```

Multiple values can be read together:

```cpp
double width;
double height;

std::cin >> width >> height;
```

Reading a string without spaces:

```cpp
std::string name;
std::cin >> name;
```

Reading a complete line, including spaces:

```cpp
std::string sentence;
std::getline(std::cin, sentence);
```

When using `std::getline` after `std::cin >>`, the remaining newline may need to be discarded:

```cpp
#include <limits>

std::cin.ignore(
    std::numeric_limits<std::streamsize>::max(),
    '\n'
);

std::getline(std::cin, sentence);
```

## 13. Conditions and `if` Statements

An `if` statement executes code when its condition is true.

```cpp
if (score >= 50) {
    std::cout << "Pass\n";
}
```

An `else` block runs when the condition is false.

```cpp
if (score >= 50) {
    std::cout << "Pass\n";
} else {
    std::cout << "Fail\n";
}
```

Multiple conditions can be tested using `else if`.

```cpp
if (score >= 80) {
    std::cout << "High Distinction\n";
} else if (score >= 70) {
    std::cout << "Distinction\n";
} else if (score >= 60) {
    std::cout << "Credit\n";
} else if (score >= 50) {
    std::cout << "Pass\n";
} else {
    std::cout << "Fail\n";
}
```

## 14. Conditional Operator

The conditional operator is a compact alternative for assigning one of two values.

```cpp
std::string result = score >= 50 ? "Pass" : "Fail";
```

It is best used for simple expressions rather than complex logic.

## 15. `switch` Statements

A `switch` statement selects a branch based on a value.

```cpp
switch (option) {
    case 1:
        std::cout << "Create\n";
        break;

    case 2:
        std::cout << "Delete\n";
        break;

    default:
        std::cout << "Unknown option\n";
        break;
}
```

`break` prevents execution from continuing into the next case.

## 16. Fixed-Size Arrays

A fixed-size array stores several values of the same type.

```cpp
int numbers[5];
```

An array can be initialised with values:

```cpp
int numbers[5] = {10, 20, 30, 40, 50};
```

The compiler can infer the size:

```cpp
int numbers[] = {10, 20, 30};
```

Array indices begin at zero.

```cpp
int first = numbers[0];
int second = numbers[1];
```

The value at an index can be changed:

```cpp
numbers[2] = 99;
```

For an array of size five, the valid indices are `0` to `4`.

Accessing an index outside the valid range causes undefined behaviour.

## 17. `std::array`

`std::array` is a safer fixed-size array type from the standard library.

```cpp
#include <array>

std::array<int, 5> numbers{10, 20, 30, 40, 50};
```

Accessing values:

```cpp
std::cout << numbers[0] << '\n';
numbers[1] = 25;
```

Getting the size:

```cpp
std::cout << numbers.size() << '\n';
```

Checked access:

```cpp
std::cout << numbers.at(2) << '\n';
```

Unlike `operator[]`, `.at()` throws an exception when the index is invalid.

## 18. Dynamic Arrays with `std::vector`

A `std::vector` is a dynamically sized sequence.

```cpp
#include <vector>

std::vector<int> numbers;
```

Initialising a vector:

```cpp
std::vector<int> numbers{10, 20, 30};
```

Creating a vector with a specific size:

```cpp
std::vector<double> values(5);
```

Adding an item:

```cpp
numbers.push_back(40);
```

Removing the last item:

```cpp
numbers.pop_back();
```

Accessing an item:

```cpp
int first = numbers[0];
int checked = numbers.at(1);
```

Getting the number of items:

```cpp
std::size_t size = numbers.size();
```

Checking whether the vector is empty:

```cpp
if (numbers.empty()) {
    std::cout << "The vector is empty\n";
}
```

For most dynamically sized collections, `std::vector` should be preferred over manually allocated arrays.

## 19. Reading an Array or Vector from Input

For a fixed-size array:

```cpp
int numbers[5];

for (int i = 0; i < 5; ++i) {
    std::cin >> numbers[i];
}
```

For a vector whose size is provided by the user:

```cpp
int n;
std::cin >> n;

std::vector<double> values(n);

for (int i = 0; i < n; ++i) {
    std::cin >> values[i];
}
```

A safer index type can also be used:

```cpp
for (std::size_t i = 0; i < values.size(); ++i) {
    std::cin >> values[i];
}
```

## 20. Two-Dimensional Arrays

A two-dimensional array stores values in rows and columns.

```cpp
int matrix[3][4];
```

This creates three rows and four columns.

Initialising a two-dimensional array:

```cpp
int matrix[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};
```

Accessing a value:

```cpp
int value = matrix[1][2]; // 6
```

Changing a value:

```cpp
matrix[0][1] = 10;
```

Reading every value:

```cpp
for (int row = 0; row < 2; ++row) {
    for (int column = 0; column < 3; ++column) {
        std::cin >> matrix[row][column];
    }
}
```

Printing every value:

```cpp
for (int row = 0; row < 2; ++row) {
    for (int column = 0; column < 3; ++column) {
        std::cout << matrix[row][column] << ' ';
    }

    std::cout << '\n';
}
```

## 21. Dynamic Two-Dimensional Vectors

A dynamically sized matrix can be represented using nested vectors.

```cpp
int rows = 3;
int columns = 4;

std::vector<std::vector<int>> matrix(
    rows,
    std::vector<int>(columns)
);
```

Accessing a value:

```cpp
matrix[1][2] = 10;
```

Traversing the matrix:

```cpp
for (std::size_t row = 0; row < matrix.size(); ++row) {
    for (std::size_t column = 0;
         column < matrix[row].size();
         ++column) {
        std::cout << matrix[row][column] << ' ';
    }

    std::cout << '\n';
}
```

## 22. `for` Loops

A `for` loop is useful when the number of iterations is known.

```cpp
for (int i = 0; i < 5; ++i) {
    std::cout << i << '\n';
}
```

The three parts are:

```cpp
for (initialisation; condition; update)
```

Example of iterating backwards:

```cpp
for (int i = 5; i > 0; --i) {
    std::cout << i << '\n';
}
```

## 23. Range-Based `for` Loops

A range-based loop visits every item in a collection.

```cpp
std::vector<int> numbers{10, 20, 30};

for (int number : numbers) {
    std::cout << number << '\n';
}
```

Using a reference allows the original values to be modified:

```cpp
for (int& number : numbers) {
    number *= 2;
}
```

Using a constant reference avoids copying while preventing modification:

```cpp
for (const std::string& name : names) {
    std::cout << name << '\n';
}
```

## 24. `while` Loops

A `while` loop repeats while its condition remains true.

```cpp
int count = 0;

while (count < 5) {
    std::cout << count << '\n';
    ++count;
}
```

A `while` loop is useful when the number of iterations is not known in advance.

Example:

```cpp
int value;

while (std::cin >> value) {
    std::cout << "Read: " << value << '\n';
}
```

## 25. `do-while` Loops

A `do-while` loop executes its body at least once.

```cpp
int option;

do {
    std::cout << "Enter 0 to exit: ";
    std::cin >> option;
} while (option != 0);
```

## 26. `break` and `continue`

`break` exits the nearest loop.

```cpp
for (int i = 0; i < 10; ++i) {
    if (i == 5) {
        break;
    }

    std::cout << i << '\n';
}
```

`continue` skips the remaining code in the current iteration.

```cpp
for (int i = 0; i < 10; ++i) {
    if (i % 2 == 0) {
        continue;
    }

    std::cout << i << '\n';
}
```

## 27. Functions

A function groups reusable behaviour.

```cpp
int add(int a, int b) {
    return a + b;
}
```

Calling the function:

```cpp
int result = add(2, 3);
```

A function that returns no value uses `void`.

```cpp
void printMessage() {
    std::cout << "Hello\n";
}
```

A function declaration can appear before `main`, with its definition later:

```cpp
int add(int a, int b);

int main() {
    std::cout << add(2, 3) << '\n';
}

int add(int a, int b) {
    return a + b;
}
```

## 28. Passing Arguments by Value

Passing by value creates a copy.

```cpp
void increase(int value) {
    ++value;
}
```

Changes to `value` do not affect the original argument.

This is normally appropriate for small primitive types such as `int`, `double`, and `bool`.

## 29. References

A reference is another name for an existing object.

```cpp
int value = 10;
int& reference = value;

reference = 20;
```

Both `value` and `reference` now contain `20`.

Passing by reference allows a function to modify the original value:

```cpp
void increase(int& value) {
    ++value;
}
```

## 30. Constant References

A constant reference avoids copying while preventing modification.

```cpp
void printName(const std::string& name) {
    std::cout << name << '\n';
}
```

This is commonly used for large objects such as strings, vectors, and user-defined structures.

## 31. Raw Pointers

A pointer stores the memory address of another object.

```cpp
int value = 10;
int* pointer = &value;
```

* `&value` obtains the address of `value`.
* `pointer` stores that address.
* `*pointer` accesses the object at the stored address.

```cpp
std::cout << *pointer << '\n';
*pointer = 20;
```

After the assignment, `value` is also `20`.

A pointer that does not refer to an object should normally be initialised to `nullptr`.

```cpp
int* pointer = nullptr;
```

It should be checked before dereferencing:

```cpp
if (pointer != nullptr) {
    std::cout << *pointer << '\n';
}
```

Raw pointers are still useful for non-owning access, but they should usually not be used to manually manage ownership of dynamically allocated memory.

## 32. Dynamic Allocation with `new` and `delete`

An object can be manually allocated using `new`.

```cpp
int* value = new int{10};
```

The memory must later be released:

```cpp
delete value;
value = nullptr;
```

An array can be dynamically allocated:

```cpp
int* values = new int[10];
```

It must be released using `delete[]`:

```cpp
delete[] values;
values = nullptr;
```

Manual memory management is error-prone. It may cause:

* Memory leaks
* Double deletion
* Dangling pointers
* Incorrect use of `delete` and `delete[]`
* Exceptions leaving memory unreleased

Modern C++ normally prefers containers and smart pointers instead.

## 33. RAII

RAII means **Resource Acquisition Is Initialisation**.

The lifetime of a resource is tied to the lifetime of an object. When the object leaves scope, its destructor releases the resource automatically.

For example:

```cpp
{
    std::vector<int> values{1, 2, 3};
} // The vector releases its memory automatically.
```

RAII applies to resources such as:

* Heap memory
* Files
* Network connections
* Locks
* Database handles

Standard containers and smart pointers use RAII to provide automatic cleanup.

## 34. `std::unique_ptr`

A `std::unique_ptr` represents exclusive ownership.

Only one `unique_ptr` can own an object at a time.

```cpp
#include <memory>

std::unique_ptr<int> value = std::make_unique<int>(10);
```

The shorter form is:

```cpp
auto value = std::make_unique<int>(10);
```

Accessing the managed object:

```cpp
std::cout << *value << '\n';
*value = 20;
```

The object is deleted automatically when the `unique_ptr` leaves scope.

```cpp
void example() {
    auto value = std::make_unique<int>(10);
} // The integer is automatically deleted here.
```

### Accessing Object Members

```cpp
struct User {
    std::string name;
};

auto user = std::make_unique<User>();
user->name = "Alex";

std::cout << user->name << '\n';
```

`pointer->member` is equivalent to:

```cpp
(*pointer).member
```

### Moving Ownership

A `unique_ptr` cannot be copied:

```cpp
auto first = std::make_unique<int>(10);

// Invalid:
// auto second = first;
```

Ownership can be transferred using `std::move`.

```cpp
auto first = std::make_unique<int>(10);
auto second = std::move(first);
```

After the move:

* `second` owns the integer.
* `first` is empty and normally compares equal to `nullptr`.

```cpp
if (!first) {
    std::cout << "first no longer owns the object\n";
}
```

### Passing `unique_ptr` to a Function

To transfer ownership into a function:

```cpp
void consume(std::unique_ptr<int> value) {
    std::cout << *value << '\n';
}

auto number = std::make_unique<int>(10);
consume(std::move(number));
```

To access the object without transferring ownership, pass a reference:

```cpp
void inspect(const int& value) {
    std::cout << value << '\n';
}

auto number = std::make_unique<int>(10);
inspect(*number);
```

A raw pointer can also represent optional non-owning access:

```cpp
void inspect(const int* value) {
    if (value != nullptr) {
        std::cout << *value << '\n';
    }
}

inspect(number.get());
```

### Releasing and Resetting

`reset()` destroys the current object and optionally replaces it.

```cpp
auto value = std::make_unique<int>(10);

value.reset(); // Deletes the managed integer.
```

Replacing the object:

```cpp
value = std::make_unique<int>(20);
```

`get()` returns the raw pointer without transferring ownership.

```cpp
int* rawPointer = value.get();
```

`release()` gives up ownership without deleting the object.

```cpp
int* rawPointer = value.release();
```

After `release()`, the caller becomes responsible for deleting the object:

```cpp
delete rawPointer;
```

`release()` should be used carefully because it returns to manual memory management.

### When to Use `unique_ptr`

Use `std::unique_ptr` when:

* One object has clear ownership.
* Ownership may need to be transferred.
* The object should be destroyed automatically.
* Shared ownership is unnecessary.

`unique_ptr` should usually be the default smart pointer.

## 35. `std::shared_ptr`

A `std::shared_ptr` represents shared ownership.

Several `shared_ptr` objects can own the same object. The object remains alive while at least one owning `shared_ptr` exists.

```cpp
auto first = std::make_shared<int>(10);
auto second = first;
```

Both pointers refer to the same integer:

```cpp
*second = 20;

std::cout << *first << '\n'; // 20
```

The object is deleted when the final owning `shared_ptr` is destroyed or reset.

### Reference Count

The number of owners can be inspected with `use_count()`:

```cpp
std::cout << first.use_count() << '\n';
```

However, program logic should generally not depend on the exact reference count.

### Resetting a Shared Pointer

```cpp
first.reset();
```

This removes `first` as an owner. The object is not destroyed if another `shared_ptr` still owns it.

### Passing a Shared Pointer

Pass by value when the function should become a shared owner:

```cpp
void store(std::shared_ptr<int> value) {
    // The function now shares ownership.
}
```

Pass by constant reference when the function only needs access to the smart pointer itself:

```cpp
void inspect(const std::shared_ptr<int>& value) {
    std::cout << *value << '\n';
}
```

Pass the managed object directly when ownership is not relevant:

```cpp
void inspectValue(const int& value) {
    std::cout << value << '\n';
}

inspectValue(*first);
```

### When to Use `shared_ptr`

Use `std::shared_ptr` when:

* Multiple independent objects genuinely share ownership.
* No single owner can be identified.
* The managed object's lifetime must continue until all owners have released it.

It should not be used merely because ownership is unclear. Shared ownership introduces reference-counting overhead and more complex lifetime relationships.

## 36. `std::weak_ptr`

A `std::weak_ptr` provides non-owning access to an object managed by `std::shared_ptr`.

It does not increase the reference count.

```cpp
auto owner = std::make_shared<int>(10);
std::weak_ptr<int> observer = owner;
```

A `weak_ptr` cannot be dereferenced directly. It must first be converted temporarily into a `shared_ptr` using `lock()`.

```cpp
if (auto value = observer.lock()) {
    std::cout << *value << '\n';
} else {
    std::cout << "The object no longer exists\n";
}
```

Checking whether the object has been destroyed:

```cpp
if (observer.expired()) {
    std::cout << "Expired\n";
}
```

### Breaking Reference Cycles

Two objects that own each other using `shared_ptr` can create a reference cycle.

```cpp
struct Person {
    std::shared_ptr<Person> friendPerson;
};
```

If two people point to each other, their reference counts may never reach zero.

A non-owning relationship should use `weak_ptr`:

```cpp
struct Person {
    std::weak_ptr<Person> friendPerson;
};
```

### When to Use `weak_ptr`

Use `std::weak_ptr` when:

* An object needs to observe a shared object without owning it.
* A back-reference is required.
* A shared ownership cycle must be avoided.
* The object may disappear, and the observer can handle that situation.

## 37. Smart Pointer Ownership Summary

| Pointer type         | Ownership model           | Copyable | Typical use                                  |
| -- | - | -: | -- |
| `std::unique_ptr<T>` | One exclusive owner       |       No | Default ownership choice                     |
| `std::shared_ptr<T>` | Multiple shared owners    |      Yes | Genuine shared lifetime                      |
| `std::weak_ptr<T>`   | Non-owning observer       |      Yes | Observing shared objects and breaking cycles |
| `T*`                 | Usually non-owning access |      Yes | Temporary or optional access                 |
| `T&`                 | Non-owning reference      |      Yes | Required access to an existing object        |

A useful ownership guideline is:

* Use values when possible.
* Use `std::unique_ptr` for exclusive ownership.
* Use `std::shared_ptr` only for genuine shared ownership.
* Use `std::weak_ptr` for non-owning observation of shared objects.
* Use raw pointers and references primarily for non-owning access.

## 38. Returning Smart Pointers

A function can return a `unique_ptr` to transfer ownership to the caller.

```cpp
std::unique_ptr<int> createValue() {
    return std::make_unique<int>(10);
}

auto value = createValue();
```

A function can return a `shared_ptr` when shared ownership is required.

```cpp
std::shared_ptr<int> createSharedValue() {
    return std::make_shared<int>(10);
}
```

## 39. Smart Pointers with Polymorphism

Smart pointers can manage objects through a base-class interface.

```cpp
#include <iostream>
#include <memory>

class Animal {
public:
    virtual ~Animal() = default;

    virtual void speak() const {
        std::cout << "Animal sound\n";
    }
};

class Dog : public Animal {
public:
    void speak() const override {
        std::cout << "Woof\n";
    }
};

int main() {
    std::unique_ptr<Animal> animal =
        std::make_unique<Dog>();

    animal->speak();
}
```

A polymorphic base class should normally have a virtual destructor so that derived objects are destroyed correctly.

## 40. Structures

A structure groups related values.

```cpp
struct Student {
    std::string name;
    int studentId;
    double mark;
};
```

Creating and using a structure:

```cpp
Student student{"Alex", 12345678, 85.5};

std::cout << student.name << '\n';
student.mark = 90.0;
```

## 41. Classes

A class combines data and behaviour.

```cpp
class Counter {
private:
    int value;

public:
    Counter() : value(0) {
    }

    void increment() {
        ++value;
    }

    int getValue() const {
        return value;
    }
};
```

Using the class:

```cpp
Counter counter;
counter.increment();

std::cout << counter.getValue() << '\n';
```

* `private` members are accessible only inside the class.
* `public` members form the class interface.
* A constructor initialises an object.
* A member function marked `const` promises not to modify the object's observable state.

## 42. Enumerations

An enumeration defines a set of named values.

```cpp
enum class Status {
    pending,
    running,
    completed
};
```

Using the enumeration:

```cpp
Status status = Status::pending;

if (status == Status::pending) {
    std::cout << "Waiting\n";
}
```

`enum class` is generally safer than a traditional unscoped `enum`.

## 43. Strings

Common string operations:

```cpp
std::string text = "Hello";

std::cout << text.length() << '\n';
std::cout << text[0] << '\n';

text += " world";
```

Comparing strings:

```cpp
if (text == "Hello") {
    std::cout << "Matched\n";
}
```

Extracting part of a string:

```cpp
std::string part = text.substr(0, 5);
```

Finding text:

```cpp
std::size_t position = text.find("world");

if (position != std::string::npos) {
    std::cout << "Found\n";
}
```

## 44. Standard Algorithms

The `<algorithm>` library provides common algorithms.

```cpp
#include <algorithm>
```

Sorting a vector:

```cpp
std::sort(values.begin(), values.end());
```

Reversing a vector:

```cpp
std::reverse(values.begin(), values.end());
```

Finding a value:

```cpp
auto iterator = std::find(
    values.begin(),
    values.end(),
    target
);

if (iterator != values.end()) {
    std::cout << "Found\n";
}
```

Checking whether a range is sorted:

```cpp
bool sorted = std::is_sorted(
    values.begin(),
    values.end()
);
```

`std::is_sorted` checks non-decreasing order by default, so equal neighbouring values are allowed. A custom comparison or explicit loop is required when the task demands strict ascending order.

## 45. Strict Ascending Order

An array is strictly ascending when every item is greater than the previous item.

```cpp
bool strictlyAscending = true;

for (std::size_t i = 1; i < values.size(); ++i) {
    if (values[i] <= values[i - 1]) {
        strictlyAscending = false;
        break;
    }
}
```

The comparison uses `<=` because both of these should fail:

* A later value is smaller.
* Two neighbouring values are equal.

Printing the result:

```cpp
std::cout << (strictlyAscending ? "YES" : "NO") << '\n';
```

## 46. Exceptions

Exceptions represent errors that interrupt normal execution.

```cpp
#include <stdexcept>

if (index >= values.size()) {
    throw std::out_of_range{"Invalid index"};
}
```

Handling an exception:

```cpp
try {
    std::cout << values.at(index) << '\n';
} catch (const std::out_of_range& error) {
    std::cerr << error.what() << '\n';
}
```

Exceptions should be used for exceptional failure conditions rather than ordinary control flow.

## 47. Input Validation

Input operations can fail.

```cpp
int value;

if (!(std::cin >> value)) {
    std::cerr << "Invalid input\n";
    return 1;
}
```

Validating a size before creating a vector:

```cpp
int n;
std::cin >> n;

if (n < 0) {
    std::cerr << "Size cannot be negative\n";
    return 1;
}
```

## 48. Useful Headers

| Header        | Common use                               |
| - | - |
| `<iostream>`  | `std::cin`, `std::cout`, `std::cerr`     |
| `<string>`    | `std::string`                            |
| `<vector>`    | `std::vector`                            |
| `<array>`     | `std::array`                             |
| `<memory>`    | Smart pointers                           |
| `<algorithm>` | Sorting, searching, and range algorithms |
| `<limits>`    | Numeric and stream limits                |
| `<stdexcept>` | Standard exception types                 |
| `<utility>`   | `std::move`, pairs and utility functions |
| `<cmath>`     | Mathematical functions                   |
| `<cstddef>`   | `std::size_t`                            |

## 49. Namespaces

Standard library names belong to the `std` namespace.

```cpp
std::cout << "Hello\n";
std::vector<int> values;
```

Although this is possible:

```cpp
using namespace std;
```

it imports every name from `std` into the current scope and may create naming conflicts.

Using explicit `std::` prefixes is clearer and safer, especially in larger programs and header files.

A limited using declaration can be used when appropriate:

```cpp
using std::cout;
using std::string;
```

## 50. Compilation

A C++ source file normally uses the `.cpp` extension.

Example filename:

```text
sorted_array.cpp
```

Compile with GCC:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic sorted_array.cpp -o sorted_array
```

Run on macOS or Linux:

```bash
./sorted_array
```

Compile with Clang:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic sorted_array.cpp -o sorted_array
```

Important compiler flags:

* `-std=c++17` selects the C++17 language standard.
* `-Wall` enables common warnings.
* `-Wextra` enables additional warnings.
* `-pedantic` checks stricter standards compliance.
* `-o sorted_array` specifies the output executable name.

## 51. Common Errors to Avoid

### Using `=` instead of `==`

Incorrect:

```cpp
if (value = 10) {
}
```

Correct:

```cpp
if (value == 10) {
}
```

### Accessing an invalid index

Incorrect:

```cpp
int values[5];
std::cout << values[5];
```

The final valid index is `4`.

### Starting adjacent comparison at index zero

Incorrect:

```cpp
for (int i = 0; i < n; ++i) {
    if (values[i] <= values[i - 1]) {
    }
}
```

When `i` is zero, `i - 1` is invalid.

Correct:

```cpp
for (int i = 1; i < n; ++i) {
    if (values[i] <= values[i - 1]) {
    }
}
```

### Forgetting braces in complex code

Braces should normally be used even for one-line blocks:

```cpp
if (condition) {
    performAction();
}
```

### Comparing floating-point values for exact equality

Floating-point calculations may contain rounding error.

Instead of:

```cpp
if (a == b) {
}
```

an approximate comparison may be required:

```cpp
#include <cmath>

constexpr double epsilon = 1e-9;

if (std::abs(a - b) < epsilon) {
    std::cout << "Approximately equal\n";
}
```

### Manually owning memory with raw pointers

Avoid:

```cpp
Widget* widget = new Widget{};

// ...

delete widget;
```

Prefer:

```cpp
auto widget = std::make_unique<Widget>();
```
