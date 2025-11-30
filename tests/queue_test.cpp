#include "../src/bunny.hpp"
#include "../src/kitty.hpp"
#include "../src/puppy.hpp"
#include "../src/queue.hpp"

#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_range.hpp>

TEST_CASE("QueueTees starts empty")
{
	QueueTees queue;
	REQUIRE(queue.size() == 0);
}

TEST_CASE("QueueTees enqueue adds cutie to queue")
{
	QueueTees queue;
	Puppy puppy;

	queue.enqueue(&puppy);

	REQUIRE(queue.size() == 1);
}

TEST_CASE("QueueTees enqueue multiple cuties increases size")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;
	Bunny bunny;

	queue.enqueue(&puppy);
	queue.enqueue(&kitty);
	queue.enqueue(&bunny);

	REQUIRE(queue.size() == 3);
}

TEST_CASE("QueueTees dequeue removes and returns cutie")
{
	QueueTees queue;
	Puppy puppy;

	queue.enqueue(&puppy);
	Cutie* dequeued = queue.dequeue();

	REQUIRE(queue.size() == 0);
	REQUIRE(dequeued == &puppy);
}

TEST_CASE("QueueTees dequeue follows FIFO order")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;
	Bunny bunny;

	queue.enqueue(&puppy);
	queue.enqueue(&kitty);
	queue.enqueue(&bunny);

	Cutie* first = queue.dequeue();
	Cutie* second = queue.dequeue();
	Cutie* third = queue.dequeue();

	REQUIRE(first == &puppy);
	REQUIRE(second == &kitty);
	REQUIRE(third == &bunny);
}

TEST_CASE("QueueTees dequeue on empty queue throws exception")
{
	QueueTees queue;

	REQUIRE_THROWS(queue.dequeue());
}

TEST_CASE("QueueTees size reflects current number of elements")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;

	REQUIRE(queue.size() == 0);

	queue.enqueue(&puppy);
	REQUIRE(queue.size() == 1);

	queue.enqueue(&kitty);
	REQUIRE(queue.size() == 2);

	queue.dequeue();
	REQUIRE(queue.size() == 1);

	queue.dequeue();
	REQUIRE(queue.size() == 0);
}

TEST_CASE("QueueTees enqueue to full queue throws exception")
{
	QueueTees queue;
	Puppy puppy;

	for (int i = 0; i < MAX_SIZE; i++)
	{
		queue.enqueue(&puppy);
	}

	REQUIRE(queue.size() == MAX_SIZE);
	REQUIRE_THROWS(queue.enqueue(&puppy));
}

TEST_CASE("QueueTees enqueue to full queue leaves queue unchanged")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;

	for (int i = 0; i < MAX_SIZE; i++)
	{
		queue.enqueue(&puppy);
	}

	int sizeBefore = queue.size();

	try
	{
		queue.enqueue(&kitty);
	}
	catch (...)
	{}

	REQUIRE(queue.size() == sizeBefore);
}

TEST_CASE("QueueTees operations maintain queue integrity")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;
	Bunny bunny;

	queue.enqueue(&puppy);
	queue.enqueue(&kitty);
	queue.dequeue();
	queue.enqueue(&bunny);

	Cutie* first = queue.dequeue();
	Cutie* second = queue.dequeue();

	REQUIRE(first == &kitty);
	REQUIRE(second == &bunny);
	REQUIRE(queue.size() == 0);
}

TEST_CASE("QueueTees can enqueue after dequeue all elements")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;

	queue.enqueue(&puppy);
	queue.dequeue();
	queue.enqueue(&kitty);

	Cutie* dequeued = queue.dequeue();

	REQUIRE(dequeued == &kitty);
	REQUIRE(queue.size() == 0);
}

TEST_CASE("QueueTees handles single element correctly")
{
	QueueTees queue;
	Bunny bunny;

	queue.enqueue(&bunny);
	Cutie* dequeued = queue.dequeue();

	REQUIRE(dequeued == &bunny);
	REQUIRE(queue.size() == 0);
}

TEST_CASE("QueueTees handles circular behavior correctly")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;
	Bunny bunny;

	queue.enqueue(&puppy);
	queue.enqueue(&kitty);
	queue.dequeue();
	queue.dequeue();
	queue.enqueue(&bunny);
	queue.enqueue(&puppy);

	Cutie* first = queue.dequeue();
	Cutie* second = queue.dequeue();

	REQUIRE(first == &bunny);
	REQUIRE(second == &puppy);
}

TEST_CASE("QueueTees multiple enqueue and dequeue cycles")
{
	QueueTees queue;
	Puppy puppy;
	Kitty kitty;

	for (int i = 0; i < 5; i++)
	{
		queue.enqueue(&puppy);
		queue.enqueue(&kitty);
		queue.dequeue();
		queue.dequeue();
	}

	REQUIRE(queue.size() == 0);
}
