#include "main.ih"

namespace {
    
    [[maybe_unused]] void moveUp(size_t lines)
    {
        cout << "\033[" << lines << "A";
    }

    void clearLine() 
    { 
        cout << "\033[2K"; 
    }
    
    void showTime(year_month_day ymd, hh_mm_ss<seconds> hms)
    {
        clearLine();
        cout << '\r'
             << setfill('0')
             << "  ["
             << static_cast<int>(ymd.year()) << '/'
             << setw(2) << static_cast<unsigned>(ymd.month()) << '/'
             << setw(2) << static_cast<unsigned>(ymd.day())   << " - "
             << setw(2) << hms.hours().count()   << ':'
             << setw(2) << hms.minutes().count() << ':'
             << setw(2) << hms.seconds().count() 
             << ']' 
             << flush;
    }
    
    void clockThreadFn(atomic<bool> &flag)
    {
        time_zone const *tz = current_zone();
        
        cout << "\n\n";
        
        while (flag)
        {
            moveUp(1);
        
            zoned_time<seconds> tLoc(tz, 
                                    floor<seconds>(system_clock::now()));
            local_time<seconds> localNow = tLoc.get_local_time();
            
            year_month_day ymd(floor<days>(localNow));
            hh_mm_ss<seconds> hms(localNow - floor<days>(localNow));
            
            showTime(ymd, hms);
            cout << '\n' << "                           " << flush;
            
            this_thread::sleep_for(seconds(1));
        }
    }
    
}

int main(int argc, char ** argv)
{
    atomic<bool> run = true;
    
    jthread clk(clockThreadFn, ref(run));
    
    string input;
    while (true)
    {
        getline(cin, input);
        if (input == "")
            cout << '\n';
        else
            break;
    }
    run = false;
}
