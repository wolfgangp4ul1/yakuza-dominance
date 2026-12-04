#include "time_system.hpp"

namespace godot
{
    void TimeSystem::set_starting_date(int year, int month) 
    {
        current_year=year;
        current_month=month;
        turn_number=0;
    }

    void TimeSystem::advance_month()
    {
        current_month++;

        if(current_month>12)
        {
            current_month=1;
            current_year++;
        }
        turn_number++;
    }
    
    int TimeSystem::get_current_year() const
    {
        return current_year;
    }

    int TimeSystem::get_current_month() const
    {
        return current_month;
    }

    int TimeSystem::get_turn_number() const
    {
        return turn_number;
    }
}