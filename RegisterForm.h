#pragma once

// NOTE: This header is included by multiple translation units. We keep the
// required assembly references here so WinForms/Drawing types always resolve.
#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "Storage.h"
#include "Models.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

namespace BikeServiceHeapSort {

public ref class RegisterForm : public Form
{
public:
    String^ CreatedUsername;

    RegisterForm()
    {
        InitializeComponent();
    }

private:
    Label^ lblTitle;
    Label^ lblUser;
    Label^ lblName;
    Label^ lblPass;
    Label^ lblPass2;
    Label^ lblHint;
    TextBox^ tbUser;
    TextBox^ tbName;
    TextBox^ tbPass;
    TextBox^ tbPass2;
    Button^ btnCreate;
    Button^ btnCancel;

    void InitializeComponent();
    void OnCreate(Object^ sender, EventArgs^ e);
};

}
