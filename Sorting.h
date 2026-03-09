#pragma once
#include "Models.h"
using namespace System;
using namespace System::Diagnostics;

namespace BikeServiceHeapSort {

public enum class OrderSortKey { DueDate = 0, FinalPrice = 1, Id = 2 };

public ref class Sorting abstract sealed
{
private:
    // Пірамідальне сортування (HeapSort)
    // Ідея:
    // 1) Будуємо MAX-heap (бінарну піраміду) у масиві: батько >= діти.
    // 2) Найбільший елемент завжди у корені (індекс 0). Міняємо його місцями
    //    з останнім елементом і "відтинаємо" кінець масиву.
    // 3) Відновлюємо властивість піраміди (sift-down / heapify) для кореня.
    // 4) Повторюємо доки розмір купи не стане 1.
    // Складність:
    //  - побудова піраміди: O(n)
    //  - кожне "виймання" максимуму: O(log n), таких n разів => O(n log n)
    // Памʼять: O(1) додатково (сортуємо "на місці").

    static void Swap(array<int>^ a, int i, int j)
    {
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }

    // Відновлює властивість MAX-heap для вузла i у діапазоні [0..n).
    // Якщо один із дітей більший за батька — міняємо та продовжуємо вниз.
    static void Heapify(array<int>^ a, int n, int i)
    {
        while (true)
        {
            int largest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            if (l < n && a[l] > a[largest]) largest = l;
            if (r < n && a[r] > a[largest]) largest = r;
            if (largest != i)
            {
                Swap(a, i, largest);
                i = largest;
            }
            else break;
        }
    }

    static void QuickSortImpl(array<int>^ a, int lo, int hi)
    {
        int i = lo, j = hi;
        int p = a[lo + (hi - lo) / 2];
        while (i <= j)
        {
            while (a[i] < p) i++;
            while (a[j] > p) j--;
            if (i <= j)
            {
                Swap(a, i, j);
                i++; j--;
            }
        }
        if (lo < j) QuickSortImpl(a, lo, j);
        if (i < hi) QuickSortImpl(a, i, hi);
    }

    static void Merge(array<int>^ a, array<int>^ tmp, int l, int m, int r)
    {
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r)
        {
            if (a[i] <= a[j]) tmp[k++] = a[i++];
            else tmp[k++] = a[j++];
        }
        while (i <= m) tmp[k++] = a[i++];
        while (j <= r) tmp[k++] = a[j++];
        for (int x = l; x <= r; x++) a[x] = tmp[x];
    }

    static void MergeSortImpl(array<int>^ a, array<int>^ tmp, int l, int r)
    {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        MergeSortImpl(a, tmp, l, m);
        MergeSortImpl(a, tmp, m + 1, r);
        Merge(a, tmp, l, m, r);
    }

public:
    static void HeapSort(array<int>^ a)
    {
        int n = a->Length;
        if (n <= 1) return;

        // 1) Побудова MAX-heap з масиву (bottom-up).
        // Починаємо з останнього батьківського вузла: n/2 - 1.
        for (int i = n / 2 - 1; i >= 0; i--)
            Heapify(a, n, i);

        // 2) Послідовно виносимо максимум у кінець.
        // Після Swap корінь може порушити властивість піраміди — відновлюємо.
        // Коли i == 0, у "купі" лишається один елемент — додаткове heapify не потрібне.
        for (int i = n - 1; i > 0; i--)
        {
            Swap(a, 0, i);
            Heapify(a, i, 0);
        }
    }

    static void QuickSort(array<int>^ a)
    {
        if (a->Length <= 1) return;
        QuickSortImpl(a, 0, a->Length - 1);
    }

    static void MergeSort(array<int>^ a)
    {
        if (a->Length <= 1) return;
        array<int>^ tmp = gcnew array<int>(a->Length);
        MergeSortImpl(a, tmp, 0, a->Length - 1);
    }

    static void InsertionSort(array<int>^ a)
    {
        for (int i = 1; i < a->Length; i++)
        {
            int key = a[i];
            int j = i - 1;
            while (j >= 0 && a[j] > key)
            {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = key;
        }
    }

    static void BubbleSort(array<int>^ a)
    {
        int n = a->Length;
        for (int i = 0; i < n; i++)
        {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; j++)
            {
                if (a[j] > a[j + 1])
                {
                    Swap(a, j, j + 1);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    // ======= Сортування масиву замовлень (для таблиці) =======
    // В адмін-панелі ми будуємо масив замовлень і сортуємо його за вибраним ключем.
    // HeapSort лишається "базовим" — саме його порівнюємо з іншими алгоритмами.
private:
    static long long KeyOf(Order^ o, OrderSortKey key)
    {
        if (o == nullptr) return 0;
        switch (key)
        {
        case OrderSortKey::DueDate:
            return o->DueDate.Ticks;
        case OrderSortKey::FinalPrice:
            return (long long)(o->FinalPrice * 100.0); // копійки
        case OrderSortKey::Id:
        default:
            return (long long)o->Id;
        }
    }

    static void SwapO(array<Order^>^ a, int i, int j)
    {
        Order^ t = a[i]; a[i] = a[j]; a[j] = t;
    }

    // Heapify для масиву замовлень (MAX-heap за вибраним ключем).
    // Використовується у пірамідальному сортуванні замовлень.
    static void HeapifyO(array<Order^>^ a, int n, int i, OrderSortKey key)
    {
        while (true)
        {
            int largest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            if (l < n && KeyOf(a[l], key) > KeyOf(a[largest], key)) largest = l;
            if (r < n && KeyOf(a[r], key) > KeyOf(a[largest], key)) largest = r;
            if (largest != i)
            {
                SwapO(a, i, largest);
                i = largest;
            }
            else break;
        }
    }

    static void QuickSortOImpl(array<Order^>^ a, int lo, int hi, OrderSortKey key)
    {
        int i = lo, j = hi;
        long long p = KeyOf(a[lo + (hi - lo) / 2], key);
        while (i <= j)
        {
            while (KeyOf(a[i], key) < p) i++;
            while (KeyOf(a[j], key) > p) j--;
            if (i <= j)
            {
                SwapO(a, i, j);
                i++; j--;
            }
        }
        if (lo < j) QuickSortOImpl(a, lo, j, key);
        if (i < hi) QuickSortOImpl(a, i, hi, key);
    }

    static void MergeO(array<Order^>^ a, array<Order^>^ tmp, int l, int m, int r, OrderSortKey key)
    {
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r)
        {
            if (KeyOf(a[i], key) <= KeyOf(a[j], key)) tmp[k++] = a[i++];
            else tmp[k++] = a[j++];
        }
        while (i <= m) tmp[k++] = a[i++];
        while (j <= r) tmp[k++] = a[j++];
        for (int x = l; x <= r; x++) a[x] = tmp[x];
    }

    static void MergeSortOImpl(array<Order^>^ a, array<Order^>^ tmp, int l, int r, OrderSortKey key)
    {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        MergeSortOImpl(a, tmp, l, m, key);
        MergeSortOImpl(a, tmp, m + 1, r, key);
        MergeO(a, tmp, l, m, r, key);
    }

public:
    static void HeapSortOrders(array<Order^>^ a, OrderSortKey key)
    {
        int n = a->Length;
        if (n <= 1) return;

        // 1) Будуємо MAX-heap по масиву замовлень.
        for (int i = n / 2 - 1; i >= 0; i--)
            HeapifyO(a, n, i, key);

        // 2) Виносимо найбільший елемент (корінь) у кінець і відновлюємо піраміду.
        // Аналогічно: коли i == 0, масив уже відсортований.
        for (int i = n - 1; i > 0; i--)
        {
            SwapO(a, 0, i);
            HeapifyO(a, i, 0, key);
        }
    }

    static void QuickSortOrders(array<Order^>^ a, OrderSortKey key)
    {
        if (a->Length <= 1) return;
        QuickSortOImpl(a, 0, a->Length - 1, key);
    }

    static void MergeSortOrders(array<Order^>^ a, OrderSortKey key)
    {
        if (a->Length <= 1) return;
        array<Order^>^ tmp = gcnew array<Order^>(a->Length);
        MergeSortOImpl(a, tmp, 0, a->Length - 1, key);
    }

    static void InsertionSortOrders(array<Order^>^ a, OrderSortKey key)
    {
        for (int i = 1; i < a->Length; i++)
        {
            Order^ cur = a[i];
            long long k = KeyOf(cur, key);
            int j = i - 1;
            while (j >= 0 && KeyOf(a[j], key) > k)
            {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = cur;
        }
    }

    static void BubbleSortOrders(array<Order^>^ a, OrderSortKey key)
    {
        int n = a->Length;
        for (int i = 0; i < n; i++)
        {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; j++)
            {
                if (KeyOf(a[j], key) > KeyOf(a[j + 1], key))
                {
                    SwapO(a, j, j + 1);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }


    static long long Measure(Action^ algo, int repeats)
    {
        Stopwatch^ sw = gcnew Stopwatch();
        sw->Start();
        for (int i = 0; i < repeats; i++) algo->Invoke();
        sw->Stop();
        return sw->ElapsedMilliseconds;
    }
};

}
