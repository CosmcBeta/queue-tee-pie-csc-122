#pragma once

#include <string>

class Cutie
{
public:
	Cutie(std::string description, int cutenessRating);
	virtual ~Cutie() = 0;

	std::string getDescription() const;
	int getCutenessRating() const;

private:
	std::string description_;
	int cutenessRating_;
};
