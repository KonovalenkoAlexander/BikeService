#pragma once
#include "BinaryHeap.h"

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;

public ref class AdminForm : public Form
{
public:
    AdminForm();

private:
    Label^ lblTitle;
    Label^ lblUser;
    Button^ btnRefresh;
    Button^ btnSave;
    Button^ btnSortCompare;
    Button^ btnUsers;
    Label^ lblSort;
    ComboBox^ cbSortAlgo;
    ComboBox^ cbSortBy;
    Button^ btnSortApply;
DataGridView^ grid;
    Label^ lblEdit;
    NumericUpDown^ nudFinalPrice;
    ComboBox^ cbStatus;
    Button^ btnApplyToSelected;

    BinaryHeap^ heap;
    System::Collections::Generic::List<Order^>^ viewOrders;
void InitializeComponent();
    void LoadData();
    void FillGrid();

    void OnRefresh(Object^ sender, EventArgs^ e);
    void OnSave(Object^ sender, EventArgs^ e);
    void OnGridSelectionChanged(Object^ sender, EventArgs^ e);
    void OnApply(Object^ sender, EventArgs^ e);
    void OnSortCompare(Object^ sender, EventArgs^ e);
    void OnUsers(Object^ sender, EventArgs^ e);

    void OnLayoutFix(Object^ sender, EventArgs^ e);

        void OnSortApply(Object^ sender, EventArgs^ e);
static String^ StatusToText(OrderStatus s);
    static OrderStatus TextToStatus(String^ s);
    static int CompareOrders(Order^ a, Order^ b);
};

}
