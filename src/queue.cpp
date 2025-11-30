#include "queue.hpp"
#include "cutie.hpp"

#include <stdexcept>

QueueTees::QueueTees(): size_(0), front_(0), rear_(0) {}

int QueueTees::size() const
{
	return size_;
}

void QueueTees::enqueue(Cutie* cutie)
{
	if (size_ == MAX_SIZE) throw std::runtime_error("Queue is full");

	rear_ = (rear_ + 1) % MAX_SIZE;
	cuties_[rear_] = cutie;
	size_++;
}

Cutie* QueueTees::dequeue()
{
	if (front_ == rear_) throw std::runtime_error("Queue is empty");
	front_ = (front_ + 1) % MAX_SIZE;
	size_--;
	return cuties_[front_];
}
