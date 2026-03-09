#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "Storage.h"

using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;

namespace BikeServiceHeapSort {

String^ Storage::DataDir()
{
    // Безпечний шлях без залежності від WinForms (уникаємо Application::StartupPath)
    String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;
    return Path::Combine(baseDir, "data");
}

String^ Storage::UsersPath()
{
    return Path::Combine(DataDir(), "users.bin");
}
String^ Storage::OrdersPath()
{
    return Path::Combine(DataDir(), "orders.bin");
}

Dictionary<DamageFlags, double>^ Storage::PriceTable()
{
    Dictionary<DamageFlags, double>^ t = gcnew Dictionary<DamageFlags, double>();
    t[DamageFlags::FlatTire] = 150.0;
    t[DamageFlags::BrakeAdjust] = 200.0;
    t[DamageFlags::ChainReplace] = 350.0;
    t[DamageFlags::GearTune] = 250.0;
    t[DamageFlags::WheelTrue] = 300.0;
    t[DamageFlags::FullService] = 800.0;
    return t;
}

double Storage::CalcAutoPrice(DamageFlags d)
{
    if (d == DamageFlags::None) return 0.0;
    auto t = PriceTable();
    double sum = 0.0;
    for each (KeyValuePair<DamageFlags, double> kv in t)
    {
        if ((d & kv.Key) == kv.Key) sum += kv.Value;
    }
    return sum;
}

void Storage::EnsureSeedData()
{
    Directory::CreateDirectory(DataDir());

    if (!File::Exists(UsersPath()))
    {
        List<User^>^ users = gcnew List<User^>();
        users->Add(gcnew User("admin", L"Адміністратор", "admin", Role::Admin));

        // 10 демо-клієнтів (пароль: 1111)
        users->Add(gcnew User("ivan",   L"Іван Петренко",      "1111", Role::Client));
        users->Add(gcnew User("olena",  L"Олена Коваль",       "1111", Role::Client));
        users->Add(gcnew User("max",    L"Максим Шевченко",    "1111", Role::Client));
        users->Add(gcnew User("katya",  L"Катерина Мельник",   "1111", Role::Client));
        users->Add(gcnew User("dmytro", L"Дмитро Бондар",      "1111", Role::Client));
        users->Add(gcnew User("nata",   L"Наталія Сидоренко",  "1111", Role::Client));
        users->Add(gcnew User("sergiy", L"Сергій Романюк",     "1111", Role::Client));
        users->Add(gcnew User("maria",  L"Марія Лисенко",      "1111", Role::Client));
        users->Add(gcnew User("vlad",   L"Влад Гончар",        "1111", Role::Client));
        users->Add(gcnew User("yulia",  L"Юлія Савчук",        "1111", Role::Client));

        SaveUsers(users);
    }
    if (!File::Exists(OrdersPath()))
    {
        BinaryHeap^ heap = gcnew BinaryHeap();
        SaveOrdersHeap(heap);
    }

    // SeedSampleOrders: якщо замовлень ще немає — створимо 10 демо-замовлень
    try
    {
        BinaryHeap^ heap = LoadOrdersHeap();
        if (heap == nullptr) heap = gcnew BinaryHeap();

        if (heap->Count == 0)
        {
            array<String^>^ users = gcnew array<String^>{
                L"ivan", L"olena", L"max", L"katya", L"dmytro", L"nata", L"sergiy", L"maria", L"vlad", L"yulia"
            };
            array<String^>^ names = gcnew array<String^>{
                L"Іван Петренко", L"Олена Коваль", L"Максим Шевченко", L"Катерина Мельник", L"Дмитро Бондар",
                L"Наталія Сидоренко", L"Сергій Романюк", L"Марія Лисенко", L"Влад Гончар", L"Юлія Савчук"
            };
            array<String^>^ phones = gcnew array<String^>{
                L"+380501827364", L"+380502946175", L"+380503718592", L"+380504263819", L"+380505937204",
                    L"+380506184730", L"+380507629851", L"+380508351976", L"+380509748263", L"+380501593807"
            };
            array<String^>^ bikes = gcnew array<String^>{
                L"Marlin 7", L"Rockhopper", L"Domane AL 2", L"Sirrus X", L"Talus 2",
                L"Scale 970", L"Polygon Xtrada", L"Crossride", L"Stance 29", L"Gravel 520"
            };
            array<String^>^ brands = gcnew array<String^>{
                L"Trek", L"Specialized", L"Trek", L"Specialized", L"GT",
                L"Scott", L"Polygon", L"Cannondale", L"Giant", L"Decathlon"
            };

            array<DamageFlags>^ dmg = gcnew array<DamageFlags>{
                (DamageFlags)((int)DamageFlags::FlatTire | (int)DamageFlags::BrakeAdjust),
                (DamageFlags)((int)DamageFlags::ChainReplace),
                (DamageFlags)((int)DamageFlags::GearTune | (int)DamageFlags::WheelTrue),
                (DamageFlags)((int)DamageFlags::FullService),
                (DamageFlags)((int)DamageFlags::FlatTire | (int)DamageFlags::WheelTrue),
                (DamageFlags)((int)DamageFlags::BrakeAdjust | (int)DamageFlags::GearTune),
                (DamageFlags)((int)DamageFlags::ChainReplace | (int)DamageFlags::BrakeAdjust),
                (DamageFlags)((int)DamageFlags::GearTune),
                (DamageFlags)((int)DamageFlags::WheelTrue | (int)DamageFlags::FullService),
                (DamageFlags)((int)DamageFlags::FlatTire)
            };

            DateTime now = DateTime::Now;

            for (int i = 0; i < 10; i++)
            {
                Order^ o = gcnew Order();
                o->Id = NextOrderId(heap);
                o->ClientUsername = users[i];
                o->ClientName = names[i];
                o->Phone = phones[i];
                o->BikeName = bikes[i];
                o->Brand = brands[i];

                o->IntakeDate = now.AddDays(-i);     // коли здали в сервіс
                o->DueDate    = now.AddDays(2 + i);  // коли треба повернути

                o->Status = (i % 3 == 0) ? OrderStatus::Accepted
                          : (i % 3 == 1) ? OrderStatus::InProgress
                                         : OrderStatus::Ready;

                o->Damages = dmg[i];
                o->Description = L"Демо-замовлення для перевірки (auto-seed).";
                o->AutoPrice = CalcAutoPrice(o->Damages);
                o->FinalPrice = o->AutoPrice;
                o->PriceManuallyEdited = false;

                heap->Insert(o);
            }

            SaveOrdersHeap(heap);
        }
    }
    catch (Exception^)
    {
        // Якщо щось пішло не так із seed-даними — ігноруємо
    }
}

List<User^>^ Storage::LoadUsers()
{
    List<User^>^ users = gcnew List<User^>();

    FileStream^ fs = gcnew FileStream(UsersPath(), FileMode::Open, FileAccess::Read, FileShare::Read);
    BinaryReader^ br = gcnew BinaryReader(fs, System::Text::Encoding::UTF8);

    try
    {
        int count = br->ReadInt32();
        for (int i = 0; i < count; i++)
        {
            String^ u = br->ReadString();
            String^ dn = br->ReadString();
            String^ p = br->ReadString();
            int r = br->ReadInt32();
            users->Add(gcnew User(u, dn, p, (Role)r));
        }
    }
    finally
    {
        br->Close();
        fs->Close();
    }
    return users;
}

void Storage::SaveUsers(List<User^>^ users)
{
    Directory::CreateDirectory(DataDir());
    FileStream^ fs = gcnew FileStream(UsersPath(), FileMode::Create, FileAccess::Write, FileShare::None);
    BinaryWriter^ bw = gcnew BinaryWriter(fs, System::Text::Encoding::UTF8);
    try
    {
        bw->Write(users->Count);
        for each (User^ u in users)
        {
            bw->Write(u->Username);
            bw->Write(u->DisplayName);
            bw->Write(u->Password);
            bw->Write((int)u->UserRole);
        }
    }
    finally
    {
        bw->Flush();
        bw->Close();
        fs->Close();
    }
}

BinaryHeap^ Storage::LoadOrdersHeap()
{
    BinaryHeap^ heap = gcnew BinaryHeap();

    FileStream^ fs = gcnew FileStream(OrdersPath(), FileMode::Open, FileAccess::Read, FileShare::Read);
    BinaryReader^ br = gcnew BinaryReader(fs, System::Text::Encoding::UTF8);

    try
    {
        int count = br->ReadInt32();
        for (int i = 0; i < count; i++)
        {
            Order^ o = gcnew Order();
            o->Id = br->ReadInt32();
            o->ClientUsername = br->ReadString();
            o->ClientName = br->ReadString();
            o->Phone = br->ReadString();
            o->BikeName = br->ReadString();
            o->Brand = br->ReadString();
            long long intakeTicks = br->ReadInt64();
            long long dueTicks = br->ReadInt64();
            o->IntakeDate = DateTime(intakeTicks);
            o->DueDate = DateTime(dueTicks);
            o->Status = (OrderStatus)br->ReadInt32();
            o->Damages = (DamageFlags)br->ReadInt32();
            o->Description = br->ReadString();
            o->AutoPrice = br->ReadDouble();
            o->FinalPrice = br->ReadDouble();
            o->PriceManuallyEdited = br->ReadBoolean();
            heap->InternalArray()->Add(o);
        }
        heap->Rebuild(); // на випадок якщо порядок у файлі змінений
    }
    catch (EndOfStreamException^)
    {
        // якщо файл пошкоджений — почнемо з пустого
        heap->Clear();
    }
    finally
    {
        br->Close();
        fs->Close();
    }
    return heap;
}

void Storage::SaveOrdersHeap(BinaryHeap^ heap)
{
    Directory::CreateDirectory(DataDir());
    FileStream^ fs = gcnew FileStream(OrdersPath(), FileMode::Create, FileAccess::Write, FileShare::None);
    BinaryWriter^ bw = gcnew BinaryWriter(fs, System::Text::Encoding::UTF8);

    try
    {
        List<Order^>^ a = heap->InternalArray();
        bw->Write(a->Count);
        for each (Order^ o in a)
        {
            bw->Write(o->Id);
            bw->Write((o->ClientUsername == nullptr ? "" : o->ClientUsername));
            bw->Write((o->ClientName == nullptr ? "" : o->ClientName));
            bw->Write((o->Phone == nullptr ? "" : o->Phone));
            bw->Write((o->BikeName == nullptr ? "" : o->BikeName));
            bw->Write((o->Brand == nullptr ? "" : o->Brand));
            bw->Write(o->IntakeDate.Ticks);
            bw->Write(o->DueDate.Ticks);
            bw->Write((int)o->Status);
            bw->Write((int)o->Damages);
            bw->Write((o->Description == nullptr ? "" : o->Description));
            bw->Write(o->AutoPrice);
            bw->Write(o->FinalPrice);
            bw->Write(o->PriceManuallyEdited);
        }
    }
    finally
    {
        bw->Flush();
        bw->Close();
        fs->Close();
    }
}

int Storage::NextOrderId(BinaryHeap^ heap)
{
    int mx = 0;
    for each (Order^ o in heap->InternalArray())
        if (o->Id > mx) mx = o->Id;
    return mx + 1;
}

}
