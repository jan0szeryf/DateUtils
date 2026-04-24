#include "DateUtils.h"
#include <sstream>
#include <algorithm>

std::tm DateUtils::toTM(std::string tm_string) {
    std::tm tm = {0,0,0,0,0,0,0,0,0};
    std::replace(tm_string.begin(), tm_string.end(), ':', ' ');
    std::stringstream ss {tm_string};
    int temp;

    ss >> temp;
    temp = abs(temp);
    tm.tm_year = (temp-1900);

    ss >> temp;
    temp = abs(temp);
    tm.tm_mon = (temp-1);

    ss >> temp;
    temp = abs(temp);
    tm.tm_mday = temp;

    ss >> temp;
    temp = abs(temp);
    tm.tm_hour = temp-1;

    ss >> temp;
    temp = abs(temp);
    tm.tm_min = temp;

    std::time_t unix = mktime(&tm);
    tm = *std::localtime(&unix);

    return tm;
}

std::string DateUtils::parseString(const std::tm& tm) {
    std::string tm_string {std::to_string((tm.tm_year+1900)) + "-"};

    if((tm.tm_mon + 1) < 10)
        tm_string += "0" + std::to_string(tm.tm_mon+1) + "-";
    else
        tm_string += std::to_string(tm.tm_mon+1) + "-";

    if(tm.tm_mday < 10)
        tm_string += "0" + std::to_string(tm.tm_mday) + " ";
    else
        tm_string += std::to_string(tm.tm_mday) + " ";

    if((tm.tm_hour) < 10)
        tm_string += "0" + std::to_string(tm.tm_hour) + ":";
    else
        tm_string += std::to_string(tm.tm_hour) + ":";

    if((tm.tm_min) < 10)
        tm_string += "0" + std::to_string(tm.tm_min);
    else
        tm_string += std::to_string(tm.tm_min);

    return tm_string;
}

std::string DateUtils::parseStringTimeOnly(const std::tm& tm) {
    std::string tm_string {""};
    
    if((tm.tm_hour) < 10)
        tm_string += "0" + std::to_string(tm.tm_hour) + ":";
    else
        tm_string += std::to_string(tm.tm_hour) + ":";

    if((tm.tm_min) < 10)
        tm_string += "0" + std::to_string(tm.tm_min);
    else
        tm_string += std::to_string(tm.tm_min);

    return tm_string;
}

std::string DateUtils::parseStringNoTime(const std::tm& tm) {
    std::string tm_string {std::to_string((tm.tm_year+1900)) + "-"};

    if((tm.tm_mon + 1) < 10)
        tm_string += "0" + std::to_string(tm.tm_mon+1) + "-";
    else
        tm_string += std::to_string(tm.tm_mon+1) + "-";

    if(tm.tm_mday < 10)
        tm_string += "0" + std::to_string(tm.tm_mday) + " ";
    else
        tm_string += std::to_string(tm.tm_mday);

    return tm_string;
}

std::tm DateUtils::getWeekStart(const std::tm& date) {
    std::tm tm = date;
    int wdays;
    if(tm.tm_wday == 0)
        wdays = 6;
    else
        wdays = tm.tm_wday-1;
    int hours = tm.tm_hour;
    int min = tm.tm_min;

    std::time_t tm_tt = mktime(&tm);
    tm_tt -= ((wdays*86400) + (hours*3600) + (min*60));

    tm = *localtime(&tm_tt);

    return tm;
}

std::tm DateUtils::getWeekEnd(const std::tm& date) {
    std::tm tm = date;
    tm = DateUtils::getWeekStart(tm);
    std::time_t tm_tt = mktime(&tm);
    tm_tt += 604800;
    tm = *localtime(&tm_tt);

    return tm;
}

std::tm DateUtils::getMonthStart(const std::tm& date) {
    std::tm tm = date;
    int mdays = tm.tm_mday-1;
    int hours = tm.tm_hour;
    int min = tm.tm_min;

    std::time_t tm_tt = mktime(&tm);
    tm_tt -= ((mdays*86400) + (hours*3600) + (min*60));

    tm = *localtime(&tm_tt);

    return tm;
}

std::tm DateUtils::getMonthEnd(const std::tm& date) {
    std::tm tm = date;
    tm.tm_mon += 1;
    tm = DateUtils::getMonthStart(tm);

    return tm;
}

std::string DateUtils::getWeekDayName(const std::tm& date) {
    switch(date.tm_wday) {
        case(1):
            return "Poniedzialek";
        case(2):
            return "Wtorek";
        case(3):
            return "Sroda";
        case(4):
            return "Czwartek";
        case(5):
            return "Piatek";
        case(6):
            return "Sobota";
        case(0):
            return "Niedziela";
        default:
            return "";
    }
}