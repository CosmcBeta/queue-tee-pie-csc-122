#include "cutie.hpp"

Cutie::Cutie(std::string description, int cutenessRating)
: description_(description), cutenessRating_(cutenessRating)
{}

Cutie::~Cutie() {}

std::string Cutie::getDescription() const
{
	return description_;
}

int Cutie::getCutenessRating() const
{
	return cutenessRating_;
}
