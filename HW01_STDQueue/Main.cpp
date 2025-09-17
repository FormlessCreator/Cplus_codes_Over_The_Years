#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "Priority_Queue.h"
#include "Main.h"

using namespace std;

template <typename T> 
void Print(std::deque<T> a_queue)
{
	std::cout << "Begining of queue......." << std::endl;
	uint count = a_queue.size();
	for (uint i = 0; i < count; ++i)
	{
		std::cout << a_queue[i];
		std::cout << std::endl;
	}
	std::cout << "End of queue............" << std::endl;
}

int main(void)
{
	// Create 2 int priority queues.
	Priority_Queue<int> firstQueue;
	Priority_Queue<int> secondQueue;

	// Push 5 disorderly data to the first queue.
	firstQueue.Push(1);
	firstQueue.Push(4);
	firstQueue.Push(6);
	firstQueue.Push(2);
	firstQueue.Push(1);

	// Print the first queue.
	firstQueue.Print();

	// Pop two items of the first queue.
	firstQueue.Pop();
	firstQueue.Pop();

	// Check the current size of the queue.
	cout << "Current Queue Size: " << firstQueue.GetSize() << endl;

	// Print the items in the queue again.
	firstQueue.Print();

	// Pop all more items.
	firstQueue.Pop();
	firstQueue.Pop();
	firstQueue.Pop();

	// Print the first queue again.
	firstQueue.Print();

	// Check if the IsEmpty function is working!
	cout << "\nIs the queue empty: " << firstQueue.IsEmpty() << endl;

	// Check the current size of the queue.
	cout << "Current Queue Size: " << firstQueue.GetSize() << "\n" << endl;

	// Push 5 disorderly data to the first queue.
	firstQueue.Push(1);
	firstQueue.Push(10);
	firstQueue.Push(6);
	firstQueue.Push(8);
	firstQueue.Push(3);

	// Print the first queue again.
	cout << "\nThe first queue contents are: " << endl;
	firstQueue.Print();

	// Push 5 disorderly data to the second queue.
	secondQueue.Push(1);
	secondQueue.Push(5);
	secondQueue.Push(2);
	secondQueue.Push(3);
	secondQueue.Push(4);

	// Print the second queue.
	secondQueue.Print();

	// Check to see if the Copy Constructor works.
	// Create a new queue and copy the first queue.
	Priority_Queue<int> copiedQueue(firstQueue);

	// Print the copied queue.
	cout << "The copied queue contents are: " << endl;
	copiedQueue.Print();

	// To check the Copy Assignment operator:
	// Make the first queue item equal to the second queue.
	firstQueue = secondQueue;

	// Print both the first and second Queue.
	cout << "The first queue contents are: " << endl;
	firstQueue.Print();

	cout << "The second queue contents are: " << endl;
	secondQueue.Print();

	// Clear memory leaks:
	_CrtDumpMemoryLeaks();

	// Create a space for the next code.
	cout << "\n\n" << endl;

	// ------------ Instructor Example Code ----------------
	//std::deque<int> myQueue;
	////Push elements
	//myQueue.push_back(0);
	//std::cout << "	just pushed +++++" << std::endl;
	//myQueue.push_back(1);
	//std::cout << "	just pushed +++++" << std::endl;
	//myQueue.push_back(2);
	//std::cout << "	just pushed +++++" << std::endl;
	////Print queue
	//Print<int>(myQueue);
	////pop an element
	//myQueue.pop_front();
	//std::cout << "		just popped -----" << std::endl;
	////add elements
	//myQueue.push_back(3);
	//std::cout << "	just pushed +++++" << std::endl;
	//myQueue.push_back(4);
	//std::cout << "	just pushed +++++" << std::endl;
	//myQueue.push_back(5);
	//std::cout << "	just pushed +++++" << std::endl;
	////Print queue
	//Print<int>(myQueue);
	//myQueue.pop_front();
	//std::cout << "		just popped -----" << std::endl;
	//myQueue.pop_front();
	//std::cout << "		just popped -----" << std::endl;
	////Print queue
	//Print<int>(myQueue);
	////clear queue
	//uint count = myQueue.size();
	//for (uint i = 0; i < count; ++i)
	//{
	//	myQueue.pop_front();
	//	std::cout << "		just popped -----" << std::endl;
	//}
	////Print queue
	//Print<int>(myQueue);

	////Complex Data usage
	//std::deque<Foo> myFooQueue;
	//for (uint i = 0; i < 10; ++i)
	//{
	//	Foo foo(i);
	//	myFooQueue.push_back(foo);
	//	std::cout << "	just pushed +++++" << std::endl;
	//	if (i % 2 == 0)
	//	{
	//		myFooQueue.pop_front();
	//		std::cout << "		just popped -----" << std::endl;
	//	}
	//}

	//std::deque<AlbertoClass> myAlbertoQueue;
	//for (uint i = 30; i < 40; ++i)
	//{
	//	AlbertoClass alberto(i);
	//	myAlbertoQueue.push_back(alberto);
	//	std::cout << "	just pushed +++++" << std::endl;
	//}
	//std::cout << "	Content" << std::endl;
	//for (uint i = 0; i < 10; ++i)
	//{
	//	std::cout << myAlbertoQueue[i] << std::endl;
	//}

	//std::cout << "Press Enter to finish." << std::endl;


	
	getchar();

}