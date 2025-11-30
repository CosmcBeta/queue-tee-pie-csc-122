#pragma once

#include "cutie.hpp"

constexpr int MAX_SIZE = 50;

class QueueTees
{
public:
	QueueTees();

	int size() const;
	void enqueue(Cutie* cutie);
	Cutie* dequeue();

private:
	Cutie* cuties_[MAX_SIZE];
	int size_, front_, rear_;
};
