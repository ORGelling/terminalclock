#include "main.ih"

namespace {
    
    bool keyPress()
    {
        struct timeval tv = {0L, 0L};
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(0, &fds); // 0 is file descriptor for stdin
        return select(1, &fds, NULL, NULL, &tv) > 0;
    }
    
    [[maybe_unused]] void moveUp(size_t lines)
    {
        cout << "\033[" << lines << "A";
    }
    
    void clearLine() 
    { 
        cout << "\033[2K"; 
    }
    
    [[maybe_unused]] void showInfo()
    {
        clearLine();
        cout << "\r      > [Ctrl+C] <   ";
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
    
}

int main(int argc, char ** argv)
{
    [[maybe_unused]] size_t lines = 1;
    
    time_zone const *tz = current_zone();
    
    
    //moveUp(1);
    //clearLine();
    
    cout << "\n\n\n";
    
    while (not keyPress())
    {
        moveUp(2);
        
        zoned_time<seconds> tLoc(tz, floor<seconds>(system_clock::now()));
        local_time<seconds> localNow = tLoc.get_local_time();
        
        year_month_day ymd(floor<days>(localNow));
        hh_mm_ss<seconds> hms(localNow - floor<days>(localNow));
        
        //showInfo();
        //cout << endl;
        showTime(ymd, hms);
        cout << "\n\n > " << flush;
        
        this_thread::sleep_for(seconds(1));
    }
}
