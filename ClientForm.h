#pragma once
#include "BinaryHeap.h"

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;

public ref class ClientForm : public Form
{
public:
    ClientForm();

private:
    Label^ lblTitle;
    Label^ lblUser;
    Button^ btnNewOrder;
    Button^ btnRefresh;
    DataGridView^ grid;
    Button^ btnLogout;

    BinaryHeap^ heap;

    void InitializeComponent();
    void LoadData();
    void FillGrid();
    void OnNewOrder(Object^ sender, EventArgs^ e);
    void OnRefresh(Object^ sender, EventArgs^ e);
    void OnLogout(Object^ sender, EventArgs^ e);
    void OnChildClosed(Object^ sender, FormClosedEventArgs^ e);
};

}
