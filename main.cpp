#include <iostream>

#include "src/bunny.hpp"
#include "src/kitty.hpp"
#include "src/puppy.hpp"
#include "src/queue.hpp"

int main()
{
	// Create a bunch of objects that implement the Cutie base class
	Puppy puppy;
	Kitty kitty;
	Bunny bunny;

	// Create a queue data structure
	QueueTees queue;

	// The size of the queue should equal zero since there are no objects in it
	std::cout << queue.size() << std::endl;

	// Add the cuties to the queue
	queue.enqueue(&puppy);
	queue.enqueue(&kitty);
	queue.enqueue(&bunny);

	// The size of the queue should equal three since there are three objects in it
	std::cout << queue.size() << std::endl;

	// The first dequeue should return the puppy
	queue.dequeue();

	// The second dequeue should return the kitty
	queue.dequeue();

	// The third dequeue should return the pygmy marmoset
	queue.dequeue();
}
