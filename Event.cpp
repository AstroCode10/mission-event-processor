#include "Event.h"
#include <string>

Event::Event(std::vector<std::string> fields) : data(std::move(fields)) {
}

int Event::get_timestamp() const {
    try {
        return std::stoi(data[Timestamp]);
    } catch (...) {
        return 0; 
    }
}

std::string Event::get_event_id() const {
    return data[Event_Id];
}

std::string Event::get_type() const {
    return data[Type];
}

std::string Event::get_severity() const {
    return data[Severity];
}

std::string Event::get_message() const {
    return data[Message];
}