#pragma once

#include <string>

class Cutie
{
public:
	Cutie(std::string description, int cutenessRating);

	virtual std::string getDescription() const = 0;
	virtual int getCutenessRating() const = 0;

private:
	std::string description_;
	int cutenessRating_;
};
