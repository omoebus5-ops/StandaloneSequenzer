#pragma once

#include <atomic>
#include <vector>
#include <iostream>

template<typename T>
class AtomicRingBuffer
{
public:
	AtomicRingBuffer(size_t size) : buffer(size), head(0), tail(0) {}

	bool push(const T& item)
	{
		size_t current_tail = tail.load(std::memory_order_relaxed);
		size_t next_tail = (current_tail + 1) % buffer.size();
		if (next_tail != head.load(std::memory_order_acquire))
		{
			buffer[current_tail] = item;
			tail.store(next_tail, std::memory_order_release);
			return true;
		}
		return false; // Buffer is full
	}

	bool pop(T& item)
	{
		size_t current_head = head.load(std::memory_order_relaxed);
		if (current_head == tail.load(std::memory_order_acquire))
		{
			return false; // Buffer is empty
		}
		item = buffer[current_head];
		head.store((current_head + 1) % buffer.size(), std::memory_order_release);
		return true;
	}

private:
	std::vector<T> buffer;
	std::atomic<size_t> head, tail;
};
