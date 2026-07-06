#include "Event.h"
#include <iostream>
#include <memory>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <algorithm>
#include <iterator>
#include <queue>
#include <functional>

// Struct to compare references in priority queue
struct CompareEventRef {
    bool operator()(const std::reference_wrapper<Event> lhs, const std::reference_wrapper<Event> rhs) const {
        return lhs.get().get_timestamp() > rhs.get().get_timestamp();
    }
};

// Function declaration
void read_file(std::vector<std::unique_ptr<Event>>& vector, std::ifstream& txt_file);
void sort_by_timestamp(std::vector<std::unique_ptr<Event>>& vector);
std::string upper(std::string str);
std::vector<std::reference_wrapper<Event>> filter(const std::vector<std::unique_ptr<Event>>& vector,
                                                 std::function<bool(const Event&)> predicate);
std::priority_queue<std::reference_wrapper<Event>, std::vector<std::reference_wrapper<Event>>, CompareEventRef> 
create_warnings(std::vector<std::unique_ptr<Event>>& vector);

int main() {

    // Read file
    std::ifstream telemetry("telemetry_events.txt");
    std::vector<std::unique_ptr<Event>> event_vector;

    // Process file
    read_file(event_vector, telemetry);
    sort_by_timestamp(event_vector);

    // Print full deduplicated, sorted mission timeline
    std::cout << "--- 1. FULL DEDUPLICATED & SORTED TIMELINE ---\n";
    for (const auto& event_ptr : event_vector) {
        std::cout << "Time: " << event_ptr->get_timestamp() 
                  << " | ID: " << event_ptr->get_event_id()
                  << " | Type: " << event_ptr->get_type() 
                  << " | Severity: " << event_ptr->get_severity() 
                  << " | Msg: " << event_ptr->get_message() << "\n";
    }
    std::cout << "\n";

    // Print result of a type-filter query (Demoing "THERMAL")
    std::cout << "--- 2. FILTERED EVENTS (TYPE: THERMAL) ---\n";
    auto thermal_events = filter(event_vector, [](const Event& e) { return e.get_type() == "THERMAL"; });
    for (const auto& e_ref : thermal_events) {
        std::cout << "Time: " << e_ref.get().get_timestamp() 
                  << " | Msg: " << e_ref.get().get_message() << "\n";
    }
    std::cout << "\n";

    // Print critical alerts from the priority queue (Popped in sorted order)
    std::cout << "--- 3. CRITICAL ALERTS FROM PRIORITY QUEUE ---\n";
    auto warning_pq = create_warnings(event_vector);
    while (!warning_pq.empty()) {
        auto e_ref = warning_pq.top();
        std::cout << "[ALERT] Time: " << e_ref.get().get_timestamp() 
                  << " | Severity: " << e_ref.get().get_severity() 
                  << " | Msg: " << e_ref.get().get_message() << "\n";
        warning_pq.pop();
    }

    return 0;
}

// Function to read file
void read_file(std::vector<std::unique_ptr<Event>>& vector, std::ifstream& txt_file) {
    std::string line;
    std::unordered_set<std::string> seen;

    while (std::getline(txt_file, line)) {
        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> fields;

        while (std::getline(ss, field, '|')) {
            fields.push_back(field);
        }

        if (fields.size() == 5 && (!seen.contains(fields[1]))) {
            seen.insert(fields[1]);
            vector.push_back(std::make_unique<Event>(std::move(fields)));
        }
    }
}

// Sorting event vector by timestamp
void sort_by_timestamp(std::vector<std::unique_ptr<Event>>& vector) {
    std::sort(vector.begin(), vector.end(), [](const std::unique_ptr<Event>& event_1,
        const std::unique_ptr<Event>& event_2) { 
            return event_1->get_timestamp() < event_2->get_timestamp(); 
        });
}

// Set all letters of a string to uppercase
std::string upper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), [](char c) { return std::toupper(c); });
    return str;
}

// Filter and return a new array based on a specific attribute of the event 
std::vector<std::reference_wrapper<Event>> filter(const std::vector<std::unique_ptr<Event>>& vector,
                                                 std::function<bool(const Event&)> predicate) {
    std::vector<std::reference_wrapper<Event>> filtered;
    for (const auto& ptr : vector) {
        if (predicate(*ptr)) {
            filtered.push_back(std::ref(*ptr));
        }
    }
    return filtered;
}

// Create the warning list
std::priority_queue<std::reference_wrapper<Event>, std::vector<std::reference_wrapper<Event>>, CompareEventRef> 
create_warnings(std::vector<std::unique_ptr<Event>>& vector) {
    std::priority_queue<std::reference_wrapper<Event>, std::vector<std::reference_wrapper<Event>>, CompareEventRef> warnings;
    auto critical_events = filter(vector, [](const Event& e) { return e.get_severity() == "CRITICAL"; });

    for (auto e_ref : critical_events) {
        warnings.push(e_ref);
    }
    return warnings;
}