// IMPORTANT: this translation unit must reference WinForms/Drawing assemblies
// *before* including the header; the header contains WinForms types.
#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "RegisterForm.h"

#include "Theme.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

namespace BikeServiceHeapSort {

void RegisterForm::InitializeComponent()
{
    this->Text = L"Велосервіс — Створити користувача";
    this->Width = 520;
    this->Height = 360;
    this->StartPosition = FormStartPosition::CenterParent;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
    this->MaximizeBox = false;
    this->MinimizeBox = false;

    lblTitle = gcnew Label();
    lblTitle->Text = L"Створення нового користувача";
    lblTitle->Font = gcnew Drawing::Font("Segoe UI", 14, Drawing::FontStyle::Bold);
    lblTitle->AutoSize = true;
    lblTitle->Left = 20;
    lblTitle->Top = 20;

    lblUser = gcnew Label();
    lblUser->Text = L"Логін:";
    lblUser->AutoSize = true;
    lblUser->Left = 20;
    lblUser->Top = 80;

    tbUser = gcnew TextBox();
    tbUser->Left = 170;
    tbUser->Top = 75;
    tbUser->Width = 300;

    lblName = gcnew Label();
    lblName->Text = L"Ім'я та Прізвище :";
    lblName->AutoSize = true;
    lblName->Left = 20;
    lblName->Top = 120;

    tbName = gcnew TextBox();
    tbName->Left = 170;
    tbName->Top = 115;
    tbName->Width = 300;

    lblPass = gcnew Label();
    lblPass->Text = L"Пароль:";
    lblPass->AutoSize = true;
    lblPass->Left = 20;
    lblPass->Top = 160;

    tbPass = gcnew TextBox();
    tbPass->Left = 170;
    tbPass->Top = 155;
    tbPass->Width = 300;
    tbPass->UseSystemPasswordChar = true;

    lblPass2 = gcnew Label();
    lblPass2->Text = L"Повтор паролю:";
    lblPass2->AutoSize = true;
    lblPass2->Left = 20;
    lblPass2->Top = 200;

    tbPass2 = gcnew TextBox();
    tbPass2->Left = 170;
    tbPass2->Top = 195;
    tbPass2->Width = 300;
    tbPass2->UseSystemPasswordChar = true;

    btnCreate = gcnew Button();
    btnCreate->Text = L"Створити";
    btnCreate->Left = 170;
    btnCreate->Top = 250;
    btnCreate->Width = 140;
    btnCreate->Click += gcnew EventHandler(this, &RegisterForm::OnCreate);

    btnCancel = gcnew Button();
    btnCancel->Text = L"Скасувати";
    btnCancel->Left = 330;
    btnCancel->Top = 250;
    btnCancel->Width = 140;
    btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

    this->AcceptButton = btnCreate;
    this->CancelButton = btnCancel;

    this->Controls->Add(lblTitle);
    this->Controls->Add(lblUser);
    this->Controls->Add(tbUser);
    this->Controls->Add(lblName);
    this->Controls->Add(tbName);
    this->Controls->Add(lblPass);
    this->Controls->Add(tbPass);
    this->Controls->Add(lblPass2);
    this->Controls->Add(tbPass2);
    this->Controls->Add(btnCreate);
    this->Controls->Add(btnCancel);

    // Hint
    lblHint = gcnew Label();
    lblHint->AutoSize = true;
    lblHint->Text = L"Після створення користувач з'явиться у списку на екрані авторизації.";
    lblHint->Location = Drawing::Point(20, 300);
    lblHint->MaximumSize = Drawing::Size(450, 0);
    this->Controls->Add(lblHint);

    /* THEME_APPLIED */
    Theme::ApplyForm(this, Theme::BgPurple());
    Theme::StyleTitle(lblTitle);
    Theme::StyleHint(lblHint);

    Theme::StyleInput(tbUser);
    Theme::StyleInput(tbName);
    Theme::StyleInput(tbPass);
    Theme::StyleInput(tbPass2);

    Theme::StylePrimary(btnCreate, Theme::Green());
    Theme::StyleSecondary(btnCancel);

}

void RegisterForm::OnCreate(Object^, EventArgs^)
{
    // C++/CLI doesn't support C#'s null-coalescing operator (??).
    // Text is usually non-null, but we guard anyway.
    String^ u = (tbUser != nullptr && tbUser->Text != nullptr) ? tbUser->Text : L"";
    String^ dn = (tbName != nullptr && tbName->Text != nullptr) ? tbName->Text : L"";
    String^ p1 = (tbPass != nullptr && tbPass->Text != nullptr) ? tbPass->Text : L"";
    String^ p2 = (tbPass2 != nullptr && tbPass2->Text != nullptr) ? tbPass2->Text : L"";

    u = u->Trim();
    dn = dn->Trim();

    if (String::IsNullOrWhiteSpace(u) || String::IsNullOrWhiteSpace(dn) || String::IsNullOrWhiteSpace(p1))
    {
        MessageBox::Show(L"Заповніть логін, ім'я та пароль.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (p1 != p2)
    {
        MessageBox::Show(L"Паролі не співпадають.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    auto users = Storage::LoadUsers();
    for each (User^ x in users)
    {
        if (String::Compare(x->Username, u, true) == 0)
        {
            MessageBox::Show(L"Такий логін вже існує. Оберіть інший.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
    }

    users->Add(gcnew User(u, dn, p1, Role::Client));
    Storage::SaveUsers(users);

    CreatedUsername = u;
    this->DialogResult = System::Windows::Forms::DialogResult::OK;
    this->Close();
}

}
