#pragma once

namespace godot
{
    class TimeSystem
    {
        private:
            int current_month=0;
            int current_year=0;
            int turn_number=0;
        public:
            void set_starting_date(int month, int year);
            void advance_month();
            int get_current_year() const;
            int get_current_month() const;
            int get_turn_number() const;
    };
}