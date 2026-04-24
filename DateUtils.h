#ifndef DATEUTILS_H
#define DATEUTILS_H

#include "Calendar.h"

class DateUtils {
	private:
		DateUtils() = delete;
	public:
		static std::tm toTM(std::string tm_string);				//returns tm gotten from tm_string in (yyyy-mm-dd hh:mm) format
		static std::string parseString(const std::tm& event);			//returns date's equivalent in string
		static std::string parseStringTimeOnly(const std::tm& event);			//returns date's equivalent in string (only hours and mins)
		static std::string parseStringNoTime(const std::tm& event);		//returns date's equivalent in string (with no hours and mins)
		static std::tm getWeekStart(const std::tm& date);				//returns date of the first day of the week which the date is in
		static std::tm getWeekEnd(const std::tm& date);					//returns date of the last day of the week which the date is in
		static std::tm getMonthStart(const std::tm& date);				//returns date of the first day of the month which the date is in
		static std::tm getMonthEnd(const std::tm& date);				//returns date of the last day of the month which the date is in
		static std::string getWeekDayName(const std::tm& date);			//returns polish name of the date's day of the week
};

#endif