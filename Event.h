#pragma once
#include <iostream>
#include <vector>
#include <string>

class Event {
    private:
        std::vector<std::string> data;
    
    public:
        enum Index { Timestamp = 0, Event_Id, Type, Severity, Message };
        
        Event(std::vector<std::string> fields);

        int get_timestamp() const;
        std::string get_event_id() const;
        std::string get_type() const;
        std::string get_severity() const;
        std::string get_message() const;
};