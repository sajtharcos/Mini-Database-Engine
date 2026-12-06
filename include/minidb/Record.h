#pragma once

#include <iosfwd>
#include <string>

namespace minidb {

/// A single row ("record") stored in the database.
///
/// A record is immutable after construction: its fields can only be read
/// through the getter functions.
class Record {
public:
    /// Creates a new record.
    /// @param id   Unique identifier of the record (e.g. "USER001").
    /// @param name Human-readable name.
    /// @param age  Age in years. Must not be negative.
    /// @throws std::invalid_argument if @p id is empty or @p age is negative.
    Record(std::string id, std::string name, int age);

    [[nodiscard]] const std::string& getId() const noexcept;
    [[nodiscard]] const std::string& getName() const noexcept;
    [[nodiscard]] int getAge() const noexcept;

    /// Writes the record in a human-readable format to @p out.
    void print(std::ostream& out) const;

    /// Writes the record to standard output (std::cout).
    void print() const;

    /// Two records are equal if all of their fields are equal.
    friend bool operator==(const Record&, const Record&) = default;

private:
    std::string id_;
    std::string name_;
    int age_;
};

/// Allows writing a record with the stream operator: `std::cout << record;`
std::ostream& operator<<(std::ostream& out, const Record& record);

} // namespace minidb
