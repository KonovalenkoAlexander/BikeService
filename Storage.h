#pragma once
#include "Models.h"
#include "BinaryHeap.h"

using namespace System;
using namespace System::Collections::Generic;

namespace BikeServiceHeapSort {

public ref class Storage abstract sealed
{
public:
    static String^ DataDir();
    static String^ UsersPath();
    static String^ OrdersPath();

    static void EnsureSeedData();
    static List<User^>^ LoadUsers();
    static void SaveUsers(List<User^>^ users);

    static BinaryHeap^ LoadOrdersHeap();
    static void SaveOrdersHeap(BinaryHeap^ heap);

    static int NextOrderId(BinaryHeap^ heap);

    // Прайс та формування ціни
    static Dictionary<DamageFlags, double>^ PriceTable();
    static double CalcAutoPrice(DamageFlags d);
};

}
