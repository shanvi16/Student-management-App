#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

/**
 * @brief Abstract base class for all entities that can be input and saved to file.
 * 
 * Provides pure virtual functions for input and persistence.
 */
class Entity {
public:
    /// @brief Collects data for the entity from user input
    virtual void input() = 0;

    /// @brief Saves entity data to the output file stream in CSV format
    /// @param file Output file stream (must be already opened)
    virtual void saveToFile(ofstream& file) = 0;

    virtual ~Entity() = default;
};

/**
 * @brief Represents a student in the system
 */
class Student : public Entity {
public:
    int id;             ///< Unique student identifier
    string name;        ///< Full name of the student
    int age;            ///< Age of the student
    string course;      ///< Enrolled course/program

    /// @brief Collects student information from console input
    void input() override;

    /// @brief Writes student data to file in CSV format: id,name,age,course
    /// @param file Output file stream
    void saveToFile(ofstream& file) override;
};

/**
 * @brief Represents an announcement/message for students
 */
class Announcement : public Entity {
public:
    int id;         ///< Unique announcement identifier
    string text;    ///< Content of the announcement

    /// @brief Collects announcement text from user
    void input() override;

    /// @brief Saves announcement in format: id,text
    /// @param file Output file stream
    void saveToFile(ofstream& file) override;
};

/**
 * @brief Represents a hostel room allocation request
 */
class HostelForm : public Entity {
public:
    int studentId;      ///< ID of the student requesting hostel
    string roomType;    ///< Type of room requested (Single/Shared)

    /// @brief Collects hostel form details from user
    void input() override;

    /// @brief Saves form in format: studentId,roomType
    /// @param file Output file stream
    void saveToFile(ofstream& file) override;
};

/**
 * @brief Represents a request for an official certificate
 */
class CertificateRequest : public Entity {
public:
    int studentId;          ///< ID of student requesting certificate
    string certificateType; ///< Type of certificate requested

    /// @brief Collects certificate request information
    void input() override;

    /// @brief Saves request in format: studentId,certificateType
    /// @param file Output file stream
    void saveToFile(ofstream& file) override;
};

/**
 * @brief Represents a recorded fee payment transaction
 */
class FeePayment : public Entity {
public:
    int studentId;    ///< ID of student who made payment
    float amountPaid; ///< Amount paid in this transaction

    /// @brief Collects payment information from user
    void input() override;

    /// @brief Saves payment record: studentId,amountPaid (with 2 decimal places)
    /// @param file Output file stream
    void saveToFile(ofstream& file) override;
};

/**
 * @brief Main application class that manages all student-related operations
 * 
 * Handles student registration, announcements, hostel, certificates and fee payments.
 * Uses file-based persistence (CSV format).
 */
class StudentApplication {
private:
    vector<Student> students;                    ///< List of all registered students
    vector<Announcement> announcements;          ///< List of all announcements
    vector<HostelForm> hostelForms;              ///< List of hostel requests
    vector<CertificateRequest> certificateRequests; ///< List of certificate requests
    vector<FeePayment> feePayments;              ///< List of fee payments

    int studentCount = 0;       ///< Auto-incrementing counter for student IDs
    int announcementCount = 0;  ///< Auto-incrementing counter for announcement IDs

    /// @brief Loads all existing data from CSV files at startup
    void loadExistingData();

public:
    /// @brief Constructor - automatically loads existing data from files
    StudentApplication();

    /// @brief Displays the main menu options
    void displayMenu() const;

    // Core operations
    /// @brief Registers a new student and assigns automatic ID
    void reportNewStudent();

    /// @brief Adds a new announcement with auto-generated ID
    void addAnnouncement();

    /// @brief Submits a new hostel room request
    void submitHostelForm();

    /// @brief Submits a new certificate request
    void requestCertificate();

    /// @brief Records a fee payment transaction
    void recordFeePayment();

    // Display operations
    /// @brief Shows list of all registered students
    void viewAllStudents() const;

    /// @brief Displays all announcements
    void viewAllAnnouncements() const;

    /// @brief Lists all submitted hostel forms
    void viewAllHostelForms() const;

    /// @brief Shows all certificate requests
    void viewAllCertificateRequests() const;

    /// @brief Displays all recorded fee payments
    void viewAllFeePayments() const;

    /// @brief Main application loop with menu-driven interface
    void run();
};

int main();
