#pragma once
#include "Models.h"

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;

public ref class UsersForm : public Form
{
public:
    UsersForm();

private:
    Label^ lblTitle;
    DataGridView^ grid;

    GroupBox^ grpAdd;
    Label^ lblUsername;
    Label^ lblName;
    Label^ lblPass;
    Label^ lblRole;
    TextBox^ tbUsername;
    TextBox^ tbName;
    TextBox^ tbPassword;
    ComboBox^ cbRole;
    Button^ btnAdd;

    Button^ btnDelete;
    Button^ btnSave;
    Button^ btnClose;

    System::Collections::Generic::List<User^>^ users;

    void InitializeComponent();
    void LoadData();
    void FillGrid();

    void OnAdd(Object^ sender, EventArgs^ e);
    void OnDelete(Object^ sender, EventArgs^ e);
    void OnSave(Object^ sender, EventArgs^ e);

    static String^ RoleToText(Role r);
    static Role TextToRole(String^ s);
};

}
