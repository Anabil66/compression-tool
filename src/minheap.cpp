#include "huffman.hpp"
#include <algorithm>
using namespace std;

int minheap::left(int x)
{
    return 2 * x + 1;
}
int minheap::right(int x)
{
    return 2 * x + 2;
}
int minheap::parent(int x)
{
    return (x - 1) / 2;
}

void minheap::heapify()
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

            if (r < heap.size() && heap[r]->weight < heap[l]->weight)
            {
                index = r;
            }

            if (heap[hi]->weight < heap[index]->weight)
                break;

            swap(heap[hi], heap[index]);
            hi = index;
        }
    }
}

node *minheap::del_node()
{
    if (heap.empty())
        return nullptr;

    node *temp = heap[0];
    swap(heap[0], heap[heap.size() - 1]);
    heap.erase(heap.end() - 1);

    int hi = 0;
    int index;
    while (true)
    {
        int l = left(hi);
        int r = right(hi);

        if (l >= heap.size())
            break;

        index = l;

        if (r < heap.size() && heap[r]->weight < heap[l]->weight)
        {
            index = r;
        }

        if (heap[hi]->weight <= heap[index]->weight)
            break;

        swap(heap[hi], heap[index]);
        hi = index;
    }

    return temp;
}

void minheap::insert(node *val)
{
    heap.push_back(val);

    int hi = heap.size() - 1;
    int index;
    while (true)
    {
        index = parent(hi);
        if (index < 0)
            break;
        if (heap[hi]->weight >= heap[index]->weight)
            break;

        swap(heap[hi], heap[index]);
        hi = index;
    }
}