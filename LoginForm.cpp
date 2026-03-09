#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "LoginForm.h"
#include "RegisterForm.h"
#include "Storage.h"
#include "AppState.h"
#include "ClientForm.h"
#include "AdminForm.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

LoginForm::LoginForm()
{
    InitializeComponent();
    LoadUsers();
}

void LoginForm::InitializeComponent()
{
    this->Text = L"Велосервіс - Авторизація";
    this->Width = 520;
    this->Height = 320;
    this->StartPosition = FormStartPosition::CenterScreen;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
    this->MaximizeBox = false;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Авторизація";
    lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 16, System::Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 20;

    lblUser = gcnew Label();
    lblUser->Text = L"Користувач:";
    lblUser->AutoSize = true;
    lblUser->Left = 20;
    lblUser->Top = 80;

    cbUsers = gcnew ComboBox();
    cbUsers->Left = 150;
    cbUsers->Top = 75;
    cbUsers->Width = 320;
    cbUsers->DropDownStyle = ComboBoxStyle::DropDownList;

    lblPass = gcnew Label();
    lblPass->Text = L"Пароль:";
    lblPass->AutoSize = true;
    lblPass->Left = 20;
    lblPass->Top = 125;

    tbPassword = gcnew TextBox();
    tbPassword->Left = 150;
    tbPassword->Top = 120;
    tbPassword->Width = 320;
    tbPassword->UseSystemPasswordChar = true;

    btnLogin = gcnew Button();
    btnLogin->Text = L"Увійти";
    btnLogin->Left = 150;
    btnLogin->Top = 170;
    btnLogin->Width = 120;
    btnLogin->Click += gcnew EventHandler(this, &LoginForm::OnLogin);

    btnRegister = gcnew Button();
    btnRegister->Text = L"Створити користувача";
    btnRegister->Left = 280;
    btnRegister->Top = 170;
    btnRegister->Width = 190;
    btnRegister->Click += gcnew EventHandler(this, &LoginForm::OnRegister);
    /*lblHint = gcnew Label();
    lblHint->Text = L"Підказка: admin/admin або ivan/1111 або olena/1111";
    lblHint->AutoSize = true;
    lblHint->Left = 20;
    lblHint->Top = 220;*/

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblUser);
    this->Controls->Add(cbUsers);
    this->Controls->Add(lblPass);
    this->Controls->Add(tbPassword);
    this->Controls->Add(btnLogin);
    this->Controls->Add(btnRegister);
    this->Controls->Add(lblHint);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgBlue());
    Theme::StyleTitle(lblTitle);
    Theme::StyleHint(lblHint);
    Theme::StyleInput(cbUsers);
    Theme::StyleInput(tbPassword);

    Theme::StylePrimary(btnLogin, Theme::Blue());
    Theme::StylePrimary(btnRegister, Theme::Purple());

}

void LoginForm::LoadUsers()
{
    users = Storage::LoadUsers();
    cbUsers->Items->Clear();
    for each (User^ u in users)
        cbUsers->Items->Add(u);
    if (cbUsers->Items->Count > 0) cbUsers->SelectedIndex = 0;
}

void LoginForm::OnLogin(Object^, EventArgs^)
{
    if (cbUsers->SelectedItem == nullptr)
    {
        MessageBox::Show(L"Оберіть користувача.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    User^ u = (User^)cbUsers->SelectedItem;
    if (tbPassword->Text != u->Password)
    {
        MessageBox::Show(L"Невірний пароль.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    AppState::CurrentUser = u;

    this->Hide();

    Form^ next = nullptr;
    if (u->UserRole == Role::Admin) next = gcnew AdminForm();
    else next = gcnew ClientForm();

    next->FormClosed += gcnew FormClosedEventHandler(this, &LoginForm::OnNextFormClosed);
    next->Show();
}

void LoginForm::OnNextFormClosed(Object^, FormClosedEventArgs^)
{
    this->Close();
}


void LoginForm::OnRegister(Object^, EventArgs^)
{
    RegisterForm^ rf = gcnew RegisterForm();
    auto res = rf->ShowDialog(this);
    if (res == System::Windows::Forms::DialogResult::OK)
    {
        String^ created = rf->CreatedUsername;
        LoadUsers();
        if (!String::IsNullOrEmpty(created))
        {
            for (int i = 0; i < cbUsers->Items->Count; i++)
            {
                User^ u = dynamic_cast<User^>(cbUsers->Items[i]);
                if (u != nullptr && String::Compare(u->Username, created, true) == 0)
                {
                    cbUsers->SelectedIndex = i;
                    break;
                }
            }
        }
        tbPassword->Text = L"";
        MessageBox::Show(L"Користувача створено. Тепер можна увійти.", L"Готово", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
}


} // namespace BikeServiceHeapSort
