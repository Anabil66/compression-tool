#pragma once

#include <vector>
#include <algorithm>

template<typename T>
class minheap
{
private:
    int left(int x)
    {
        return 2 * x + 1;
    }

    int right(int x)
    {
        return 2 * x + 2;
    }

    int parent(int x)
    {
        return (x - 1) / 2;
    }

public:
    std::vector<T*> heap;

    void heapify()
    {
        for (int i = heap.size() / 2 - 1; i >= 0; i--)
        {
            int hi = i;
            int index;

            while (true)
            {
                int l = left(hi);
                int r = right(hi);

                if (l >= heap.size())
                    break;

                index = l;

                if (r < heap.size() &&
                    heap[r]->weight < heap[l]->weight)
                {
                    index = r;
                }

                if (heap[hi]->weight <= heap[index]->weight)
                    break;

                std::swap(heap[hi], heap[index]);

                hi = index;
            }
        }
    }

    T* del_node()
    {
        if (heap.empty())
            return nullptr;

        T* temp = heap[0];

        std::swap(heap[0], heap[heap.size() - 1]);

        heap.pop_back();

        int hi = 0;
        int index;

        while (true)
        {
            int l = left(hi);
            int r = right(hi);

            if (l >= heap.size())
                break;

            index = l;

            if (r < heap.size() &&
                heap[r]->weight < heap[l]->weight)
            {
                index = r;
            }

            if (heap[hi]->weight <= heap[index]->weight)
                break;

            std::swap(heap[hi], heap[index]);

            hi = index;
        }

        return temp;
    }

    void insert(T* val)
    {
        heap.push_back(val);

        int hi = heap.size() - 1;

        while (true)
        {
            int index = parent(hi);

            if (index < 0)
                break;

            if (heap[hi]->weight >= heap[index]->weight)
                break;

            std::swap(heap[hi], heap[index]);

            hi = index;
        }
    }
};