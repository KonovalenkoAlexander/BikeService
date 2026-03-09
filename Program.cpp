#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "LoginForm.h"
#include "Storage.h"

using namespace System;
using namespace System::Windows::Forms;



#using <System.IO.dll>
using namespace System::IO;

static void LogLine(String^ s)
{
    try
    {
        String^ p = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "startup.log");
        File::AppendAllText(p, DateTime::Now.ToString("yyyy-MM-dd HH:mm:ss.fff") + "  " + s + Environment::NewLine);
    }
    catch (Exception^) {}
}

// ВАЖЛИВО:
// 1) Лінкер налаштований на mainCRTStartup => потрібен саме int main().
// 2) Для WinForms потрібен STA => ставимо атрибут [STAThread] (НЕ SetApartmentState вручну).
[STAThreadAttribute]
int main()
{
    LogLine(L"ENTER main()");
    try
    {
        LogLine(L"EnableVisualStyles()");
        Application::EnableVisualStyles();
        LogLine(L"SetCompatibleTextRenderingDefault(false)");
        Application::SetCompatibleTextRenderingDefault(false);

        LogLine(L"EnsureSeedData()");
        BikeServiceHeapSort::Storage::EnsureSeedData();

        LogLine(L"Run(LoginForm)");
        Application::Run(gcnew BikeServiceHeapSort::LoginForm());

        LogLine(L"EXIT Application::Run (normal)");
        return 0;
    }
    catch (Exception^ ex)
    {
        LogLine(L"EXCEPTION: " + ex->GetType()->FullName + L"  " + ex->Message);
        MessageBox::Show(ex->ToString(), "Startup error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return 1;
    }
}

