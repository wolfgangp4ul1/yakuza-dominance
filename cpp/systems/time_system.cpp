#include "time_system.hpp"

namespace godot
{
    bool TimeSystem::set_starting_date(int month, int year) 
    {
        if(month<1 || month>12 || year<1)
        {
            return false;
        }

        current_month=month;
        current_year=year;
        turn_number=0;

        return true;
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