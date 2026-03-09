#pragma once
#include "Models.h"

using namespace System;
using namespace System::Collections::Generic;

namespace BikeServiceHeapSort {

// Мін-heap за DueDate (чим раніше треба повернути, тим L"вище" у піраміді)
public ref class BinaryHeap sealed
{
private:
    List<Order^>^ _a;

    bool Less(int i, int j)
    {
        // true якщо i має бути вище (менший DueDate)
        return _a[i]->KeyDueTicks() < _a[j]->KeyDueTicks();
    }

    void Swap(int i, int j)
    {
        Order^ tmp = _a[i];
        _a[i] = _a[j];
        _a[j] = tmp;
    }

public:
    BinaryHeap()
    {
        _a = gcnew List<Order^>();
    }

    property int Count { int get() { return _a->Count; } }

    void Clear()
    {
        _a->Clear();
    }

    List<Order^>^ InternalArray()
    {
        return _a;
    }

    Order^ Peek()
    {
        if (_a->Count == 0) return nullptr;
        return _a[0];
    }

    void Insert(Order^ x)
    {
        _a->Add(x);
        HeapifyUp(_a->Count - 1);
    }

    void HeapifyUp(int i)
    {
        while (i > 0)
        {
            int p = (i - 1) / 2;
            if (Less(i, p))
            {
                Swap(i, p);
                i = p;
            }
            else break;
        }
    }

    void HeapifyDown(int i)
    {
        int n = _a->Count;
        while (true)
        {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int best = i;

            if (l < n && Less(l, best)) best = l;
            if (r < n && Less(r, best)) best = r;

            if (best != i)
            {
                Swap(i, best);
                i = best;
            }
            else break;
        }
    }

    void Rebuild()
    {
        // heapify all (bottom-up)
        for (int i = _a->Count / 2 - 1; i >= 0; --i)
            HeapifyDown(i);
    }

    // Для зручності відображення
    List<Order^>^ ToList()
    {
        List<Order^>^ copy = gcnew List<Order^>(_a);
        return copy;
    }

    // Пошук за Id
    Order^ FindById(int id)
    {
        for each (Order^ o in _a)
            if (o->Id == id) return o;
        return nullptr;
    }
};

}
