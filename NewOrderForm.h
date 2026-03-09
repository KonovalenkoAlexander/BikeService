#pragma once

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;

public ref class NewOrderForm : public Form
{
public:
    NewOrderForm();

private:
    Label^ lblTitle;
    Label^ lblPhone;
    Label^ lblBike;
    Label^ lblBrand;
    Label^ lblDue;
    Label^ lblDamages;
    Label^ lblDesc;
    Label^ lblAutoPrice;
    Label^ lblAutoPriceValue;

    TextBox^ tbPhone;
    TextBox^ tbBike;
    ComboBox^ cbBrand;
    DateTimePicker^ dpDue;
    CheckedListBox^ clbDamages;
    TextBox^ tbDesc;

    Button^ btnCreate;
    Button^ btnCancel;

    void InitializeComponent();
    void UpdateAutoPrice();
    void OnDamagesItemCheck(Object^ sender, ItemCheckEventArgs^ e);
    void OnBrandChanged(Object^ sender, EventArgs^ e);
    void OnCreate(Object^ sender, EventArgs^ e);
    void OnCancel(Object^ sender, EventArgs^ e);
};

}
