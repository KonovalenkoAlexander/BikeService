#pragma once

#include "Models.h"

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;

public ref class SortCompareForm : public Form
{
public:
    SortCompareForm();
    SortCompareForm(Order^ baseOrder);

private:
    Order^ _baseOrder; // запис замовлення, з якого генеруємо тестові дані

    Label^ lblTitle;
    Label^ lblBase;
    Label^ lblN;
    Label^ lblRepeats;
    NumericUpDown^ nudN;
    NumericUpDown^ nudRepeats;
    Button^ btnRun;
    DataGridView^ grid;
    Label^ lblNote;

    void InitializeComponent();
    void OnRun(Object^ sender, EventArgs^ e);
};

}
