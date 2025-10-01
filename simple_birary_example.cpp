#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>

struct Person {
    int age;
    double salary;
    char name[50];  
    bool isEmployed;
    Person(int a, double s, const std::string& n, bool emp)
        : age(a), salary(s), isEmployed(emp) {
        std::strncpy(name, n.c_str(), sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';  // Ensure null termination
    }
    Person() : age(0), salary(0.0), isEmployed(false) {
        std::memset(name, 0, sizeof(name));
    }
};

bool serializeData(const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary | std::ios::out);

    if (!outFile.is_open()) {
        std::cerr << "Failed to open file for writing: " << filename << std::endl;
        return false;
    }

    std::cout << "=== SERIALIZING DATA ===" << std::endl;

    // Serialize individual primitive types
    int magicNumber = 0xDEADBEEF;
    float pi = 3.14159f;
    double e = 2.71828;

    std::cout << "Writing magic number: 0x" << std::hex << magicNumber << std::dec << std::endl;
    std::cout << "Writing pi: " << pi << std::endl;
    std::cout << "Writing e: " << e << std::endl;

    outFile.write(reinterpret_cast<const char*>(&magicNumber), sizeof(magicNumber));
    outFile.write(reinterpret_cast<const char*>(&pi), sizeof(pi));
    outFile.write(reinterpret_cast<const char*>(&e), sizeof(e));

    // Serialize a struct
    Person person1(25, 75000.50, "Alice Johnson", true);
    Person person2(32, 90000.75, "Bob Smith", false);

    std::cout << "Writing person 1: " << person1.name << ", age " << person1.age << std::endl;
    std::cout << "Writing person 2: " << person2.name << ", age " << person2.age << std::endl;

    outFile.write(reinterpret_cast<const char*>(&person1), sizeof(Person));
    outFile.write(reinterpret_cast<const char*>(&person2), sizeof(Person));

    // Serialize a vector of integers
    std::vector<int> numbers = { 10, 20, 30, 40, 50 };
    size_t vectorSize = numbers.size();

    std::cout << "Writing vector of " << vectorSize << " integers" << std::endl;

    // First write the size, then the data
    outFile.write(reinterpret_cast<const char*>(&vectorSize), sizeof(vectorSize));
    outFile.write(reinterpret_cast<const char*>(numbers.data()),
        vectorSize * sizeof(int));

    // Serialize a string (length-prefixed)
    std::string message = "Hello Binary World!";
    size_t messageLength = message.length();

    std::cout << "Writing string: \"" << message << "\"" << std::endl;

    outFile.write(reinterpret_cast<const char*>(&messageLength), sizeof(messageLength));
    outFile.write(message.c_str(), messageLength);

    outFile.close();
    std::cout << "Serialization completed successfully!" << std::endl;
    return true;
}

// Function to deserialize data from binary stream
bool deserializeData(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary | std::ios::in);

    if (!inFile.is_open()) {
        std::cerr << "Failed to open file for reading: " << filename << std::endl;
        return false;
    }

    std::cout << "\n=== DESERIALIZING DATA ===" << std::endl;

    // Deserialize primitive types
    int magicNumber;
    float pi;
    double e;

    inFile.read(reinterpret_cast<char*>(&magicNumber), sizeof(magicNumber));
    inFile.read(reinterpret_cast<char*>(&pi), sizeof(pi));
    inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

    std::cout << "Read magic number: 0x" << std::hex << magicNumber << std::dec << std::endl;
    std::cout << "Read pi: " << pi << std::endl;
    std::cout << "Read e: " << e << std::endl;

    // Deserialize structs
    Person person1, person2;

    inFile.read(reinterpret_cast<char*>(&person1), sizeof(Person));
    inFile.read(reinterpret_cast<char*>(&person2), sizeof(Person));

    std::cout << "Read person 1: " << person1.name << ", age " << person1.age
        << ", salary $" << person1.salary
        << ", employed: " << (person1.isEmployed ? "Yes" : "No") << std::endl;
    std::cout << "Read person 2: " << person2.name << ", age " << person2.age
        << ", salary $" << person2.salary
        << ", employed: " << (person2.isEmployed ? "Yes" : "No") << std::endl;

    // Deserialize vector
    size_t vectorSize;
    inFile.read(reinterpret_cast<char*>(&vectorSize), sizeof(vectorSize));

    std::vector<int> numbers(vectorSize);
    inFile.read(reinterpret_cast<char*>(numbers.data()),
        vectorSize * sizeof(int));

    std::cout << "Read vector of " << vectorSize << " integers: ";
    for (size_t i = 0; i < numbers.size(); ++i) {
        std::cout << numbers[i];
        if (i < numbers.size() - 1) std::cout << ", ";
    }
    std::cout << std::endl;

    // Deserialize string
    size_t messageLength;
    inFile.read(reinterpret_cast<char*>(&messageLength), sizeof(messageLength));

    std::string message(messageLength, '\0');
    inFile.read(&message[0], messageLength);

    std::cout << "Read string: \"" << message << "\"" << std::endl;

    inFile.close();
    std::cout << "Deserialization completed successfully!" << std::endl;
    return true;
}

// Advanced example with error checking and file validation
bool validateBinaryFile(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary | std::ios::ate);

    if (!inFile.is_open()) {
        return false;
    }

    // Get file size
    std::streamsize fileSize = inFile.tellg();
    inFile.seekg(0, std::ios::beg);

    std::cout << "\nFile validation:" << std::endl;
    std::cout << "Binary file size: " << fileSize << " bytes" << std::endl;

    // Calculate expected size
    size_t expectedSize = sizeof(int) + sizeof(float) + sizeof(double) +
        2 * sizeof(Person) + sizeof(size_t) + 5 * sizeof(int) +
        sizeof(size_t) + 19; // "Hello Binary World!" length

    std::cout << "Expected size: " << expectedSize << " bytes" << std::endl;
    std::cout << "Size match: " << (fileSize == expectedSize ? "Yes" : "No") << std::endl;

    return fileSize == expectedSize;
}

int main() {
    const std::string filename = "binary_data.bin";

    // Serialize data to binary file
    if (!serializeData(filename)) {
        return 1;
    }

    // Validate the binary file
    validateBinaryFile(filename);

    // Deserialize data from binary file
    if (!deserializeData(filename)) {
        return 1;
    }

    std::cout << "\nBinary serialization/deserialization demo completed!" << std::endl;

    return 0;
}
