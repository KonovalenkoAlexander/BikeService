#pragma once
#include "Models.h"

namespace BikeServiceHeapSort {

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

public ref class LoginForm : public Form
{
public:
    LoginForm();

private:
    ComboBox^ cbUsers;
    TextBox^ tbPassword;
    Button^ btnLogin;
    Button^ btnRegister;
    Label^ lblTitle;
    Label^ lblUser;
    Label^ lblPass;
    Label^ lblHint;

    List<User^>^ users;

    void InitializeComponent();
    void LoadUsers();
    void OnLogin(Object^ sender, EventArgs^ e);
    void OnRegister(Object^ sender, EventArgs^ e);
    void OnNextFormClosed(Object^ sender, FormClosedEventArgs^ e);
};

}
