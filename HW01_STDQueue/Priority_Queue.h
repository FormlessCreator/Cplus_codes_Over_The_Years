#pragma once
#include <stdexcept>
#include <iostream>
#include <algorithm>
using namespace std;

template <class T>

class Priority_Queue
{
public:
	Priority_Queue();
	~Priority_Queue();
	Priority_Queue(const Priority_Queue<T>& other);
	Priority_Queue<T>& operator=(const Priority_Queue<T>& other);
	void Push(const T& data);
	void Pop();
	void Print();
	int GetSize();
	bool IsEmpty();

private:
	unsigned int* arraySize;
	unsigned int* queueSize;
	T* itemsArray;
	T* newItemsArray;
};

/// <summary>
/// This function initializes the queue with default values in
/// memory as the class is created.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
template<class T>
inline Priority_Queue<T>::Priority_Queue()
{
	// Intialize default values for the variables.
	arraySize = new unsigned int(2);
	queueSize = new unsigned int(0);

	// Create an new array using the array size.
	itemsArray = new T[*arraySize];
}

/// <summary>
/// This function deletes the memory of the class variables.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
template<class T>
inline Priority_Queue<T>::~Priority_Queue()
{
	// Delete the memory of the private variables.
	delete arraySize;
	delete queueSize;
	delete[] itemsArray;
}

/// <summary>
/// This Copy Constructor function copies another similar queue
/// to its class.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
/// <param name="other">The copied queue class.</param>
template<class T>
inline Priority_Queue<T>::Priority_Queue(const Priority_Queue<T>& other)
{
	// If the arraySize has an assigned value in memory.
	if (arraySize != nullptr)
	{
		// Delete its memory and set to nullptr.
		delete arraySize;
		arraySize = nullptr;
	}

	// If the queueSize has an assigned value in memory.
	if (queueSize != nullptr)
	{
		// Delete its memory and set it to nullptr.
		delete queueSize;
		queueSize = nullptr;
	}

	// If the itemsArray has an pointer array with values in memory.
	if (itemsArray != nullptr)
	{
		// Delete its memory and set it to a nullptr.
		delete[] itemsArray;
		itemsArray = nullptr;
	}

	// Copy the other queue variables value to this class.
	arraySize = new unsigned int(*other.arraySize);
	queueSize = new unsigned int(*other.queueSize);

	// Create a new itemsArray size for this class using the new arraySize.
	itemsArray = new T[*arraySize];

	// Use a for loop to copy all the items in the other queue array.
	for (unsigned int loop = 0; loop < *queueSize; ++loop)
	{
		itemsArray[loop] = other.itemsArray[loop];
	}
}

/// <summary>
/// This Copy Assignment Operator function sets another queue class
/// equal to this queue class.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
/// <param name="other">The copied queue.</param>
/// <returns>The finalized queue.</returns>
template<class T>
inline Priority_Queue<T>& Priority_Queue<T>::operator=(const Priority_Queue<T>& other)
{
	// If the other queue class is similar to this class.
	if (this == &other)
	{
		// Return this dereferenced queue class.
		return *this;
	}

	// If the arraysize has an assigned value in memory.
	if (arraySize != nullptr)
	{
		// Delete its memory and set to nullptr.
		delete arraySize;
		arraySize = nullptr;
	}

	// If the queueSize has an assigned value in memory.
	if (queueSize != nullptr)
	{
		// Delete its memory and set it to nullptr.
		delete queueSize;
		queueSize = nullptr;
	}

	// If the itemsArray has an pointer array with values in memory.
	if (itemsArray != nullptr)
	{
		// Delete its memory and set it to a nullptr.
		delete[] itemsArray;
		itemsArray = nullptr;
	}

	// Copy the other queue variables value to this class.
	arraySize = new unsigned int(*other.arraySize);
	queueSize = new unsigned int(*other.queueSize);

	// Create a new itemsArray size for this class using the new arraySize.
	itemsArray = new T[*arraySize];

	// Use a for loop to copy all the items in the other queue array.
	for (unsigned int loop = 0; loop < *queueSize; ++loop)
	{
		itemsArray[loop] = other.itemsArray[loop];
	}

	// Return this dereferenced class.
	return *this;
}

/// <summary>
/// This function sorts the input value data from lowest to highest
/// and add the data to the queue.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
/// <param name="data">The new data input.</param>
template<class T>
inline void Priority_Queue<T>::Push(const T& data)
{
	// If the arraySize equal to the queueSize.
	if (*arraySize == *queueSize)
	{
		// Create a new arraySize on memory.
		unsigned int newArraySize;

		// Multiply the current arraySize by 2 for the newArraySize.
		newArraySize = *arraySize * 2;

		// Delete the arraySize.
		delete arraySize;
		arraySize = nullptr;

		// Set the newArraySize to the arraySize.
		arraySize = new unsigned int (newArraySize);

		// Create a new itemsArray with the new arraySize.
		T* newItemsArray = new T[newArraySize];

		// Use a for loop to copy the items current array to the new array.
		for (unsigned int loop = 0; loop < *queueSize; ++loop)
		{
			newItemsArray[loop] = itemsArray[loop];
		}

		// Delete the itemsArray.
		delete[] itemsArray;

		// Set the itemsArray to the newItemsArray.
		itemsArray = newItemsArray;

		#pragma region Error issue & fix:

		// Help me:
		// I deleted the newItemsArray. It gives me an error if I uncomment.
		// delete[] newItemsArray;

		// Found the issue: [ I left this comment to remember this error ]
		/* Both the newItemsArray and the itemsArray points to the same memory
		 * allocation. */
		// Deleting newItemsArray deletes the items array.
		// I don't need to delete the newItemsArray.

		#pragma endregion
	}

	// Add the new item to the itemsArray.
	itemsArray[*queueSize] = data;

	// Inform the user that the item has been pushed to the queue.
	cout << data << " has been added to the Queue." << endl;

	// Increase the queueSize.
	*queueSize += 1;

	/* My instructor told me Proffesor Alberto told me it is
	 * okay to use this sort algorithm.*/
	// Using std::sort, sort the items in the itemsArray.
	sort(itemsArray, itemsArray + *queueSize);
}

/// <summary>
/// This fuction pops the first item on the queue and sorts
/// the queue.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
template<class T>
inline void Priority_Queue<T>::Pop()
{
	// If the queue is not empty.
	if (!IsEmpty())
	{
		// Reduce the queueSize by 1.
		*queueSize -= 1;

		// Get the item that is removed.
		T data = itemsArray[0];

		// Use a for loop to shift the items down by 1.
		for (unsigned int i = 0; i < *queueSize; ++i)
		{
			// Make the first item the second item, and so forth.
			itemsArray[i] = itemsArray[i + 1];
		}

		// Inform the user that the item has been popped from the queue.
		cout << data << " has been removed from the Queue." << endl;

		return;
	}
	
	// Inform the user the queue is empty.
	cout << "Sorry, the Queue currently empty!" << endl;
}


/// <summary>
/// This prints out the items in the queue.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
template<class T>
inline void Priority_Queue<T>::Print()
{
	// If the queue is empty.
	if (IsEmpty())
	{
		// Inform the user the queue is empty.
		cout << "Sorry, the Queue currently empty!" << endl;
	}

	// Else:
	// Use a for loop.
	for (unsigned int loop = 0; loop < *queueSize; ++loop)
	{
		// Print out the items.
		if (loop == 0)
		{
			cout << "Queue items: { " << itemsArray[loop] << ", ";
		}

		if (loop > 0 && loop != *queueSize - 1)
		{
			cout << itemsArray[loop] << ", ";
		}

		if (loop == *queueSize - 1)
		{
			cout << itemsArray[loop] << " }\n" << endl;
		}
	}
}

/// <summary>
/// This function returns the number of entries of the queue.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
/// <returns>An int or exception.</returns>
template<class T>
inline int Priority_Queue<T>::GetSize()
{
	// Return the current queueSize.
	return *queueSize;
}

/// <summary>
/// This checks if the queue is empty.
/// </summary>
/// <typeparam name="T">A generic type name.</typeparam>
/// <returns>A boolean.</returns>
template<class T>
inline bool Priority_Queue<T>::IsEmpty()
{
	// If queueSize is not less than or equal to zero.
	if (*queueSize == 0)
	{
		// Return true.
		return true;
	}

	// Else return;
	return false;
}
