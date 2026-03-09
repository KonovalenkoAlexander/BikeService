#pragma once
using namespace System;
using namespace System::Collections::Generic;

namespace BikeServiceHeapSort {

public enum class Role
{
    Client = 0,
    Admin = 1
};

public enum class OrderStatus
{
    Accepted = 0,     // Прийнято
    InProgress = 1,   // В роботі
    Ready = 2,        // Готово
    Returned = 3      // Видано
};

[Flags]
public enum class DamageFlags
{
    None = 0,
    FlatTire = 1 << 0,        // Прокол/камера
    BrakeAdjust = 1 << 1,     // Налаштування гальм
    ChainReplace = 1 << 2,    // Заміна ланцюга
    GearTune = 1 << 3,        // Налаштування передач
    WheelTrue = 1 << 4,       // Правка колеса
    FullService = 1 << 5      // Повне ТО
};

public ref class User sealed
{
public:
    String^ Username;
    String^ DisplayName;
    String^ Password; // для навчального проєкту зберігаємо просто
    Role UserRole;

    User() {}
    User(String^ u, String^ dn, String^ p, Role r) : Username(u), DisplayName(dn), Password(p), UserRole(r) {}

    virtual String^ ToString() override
    {
        return DisplayName + " (" + Username + ")";
    }
};

public ref class Order sealed
{
public:
    int Id;
    String^ ClientUsername;
    String^ ClientName;
    String^ Phone;
    String^ BikeName;
    String^ Brand;
    DateTime IntakeDate;
    DateTime DueDate;
    OrderStatus Status;
    DamageFlags Damages;
    String^ Description;
    double AutoPrice;
    double FinalPrice;
    bool PriceManuallyEdited;

    Order()
    {
        Id = 0;
        IntakeDate = DateTime::Now;
        DueDate = DateTime::Now.AddDays(3);
        Status = OrderStatus::Accepted;
        Damages = DamageFlags::None;
        Description = "";
        AutoPrice = 0.0;
        FinalPrice = 0.0;
        PriceManuallyEdited = false;
    }

    long long KeyDueTicks()
    {
        return DueDate.Ticks;
    }

    String^ DamagesToText()
    {
        if (Damages == DamageFlags::None) return L"Немає";
        List<String^>^ parts = gcnew List<String^>();
        if ((Damages & DamageFlags::FlatTire) == DamageFlags::FlatTire) parts->Add(L"Прокол/камера");
        if ((Damages & DamageFlags::BrakeAdjust) == DamageFlags::BrakeAdjust) parts->Add(L"Гальма");
        if ((Damages & DamageFlags::ChainReplace) == DamageFlags::ChainReplace) parts->Add(L"Ланцюг");
        if ((Damages & DamageFlags::GearTune) == DamageFlags::GearTune) parts->Add(L"Передачі");
        if ((Damages & DamageFlags::WheelTrue) == DamageFlags::WheelTrue) parts->Add(L"Колесо");
        if ((Damages & DamageFlags::FullService) == DamageFlags::FullService) parts->Add(L"Повне ТО");
        return String::Join(", ", parts->ToArray());
    }
};

}
