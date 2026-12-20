#include <iostream>
#include <memory>
using namespace std;

// --- Abstract Products ---
struct Chair {
    virtual ~Chair() = default;
    virtual void sitOn() const = 0;
};

struct Sofa {
    virtual ~Sofa() = default;
    virtual void lieOn() const = 0;
};

struct CoffeeTable {
    virtual ~CoffeeTable() = default;
    virtual void putCoffee() const = 0;
};

// --- Concrete Products: Modern Family ---
struct ModernChair : Chair {
    void sitOn() const override { cout << "Sitting on a sleek Modern chair\n"; }
};
struct ModernSofa : Sofa {
    void lieOn() const override { cout << "Lounging on a minimalist Modern sofa\n"; }
};
struct ModernCoffeeTable : CoffeeTable {
    void putCoffee() const override { cout << "Coffee on a glass Modern table\n"; }
};

// --- Concrete Products: Victorian Family ---
struct VictorianChair : Chair {
    void sitOn() const override { cout << "Sitting on a carved Victorian chair\n"; }
};
struct VictorianSofa : Sofa {
    void lieOn() const override { cout << "Lounging on a tufted Victorian sofa\n"; }
};
struct VictorianCoffeeTable : CoffeeTable {
    void putCoffee() const override { cout << "Coffee on an ornate Victorian table\n"; }
};

// --- Concrete Products: Royal Family ---
struct RoyalChair : Chair {
    void sitOn() const override { cout << "Sitting on a gold-trimmed Royal chair\n"; }
};
struct RoyalSofa : Sofa {
    void lieOn() const override { cout << "Lounging on a velvet Royal sofa\n"; }
};
struct RoyalCoffeeTable : CoffeeTable {
    void putCoffee() const override { cout << "Coffee on a marble Royal table\n"; }
};

// --- Abstract Factory ---
struct FurnitureFactory {
    virtual ~FurnitureFactory() = default;
    virtual unique_ptr<Chair> createChair() const = 0;
    virtual unique_ptr<Sofa> createSofa() const = 0;
    virtual unique_ptr<CoffeeTable> createCoffeeTable() const = 0;
};

// --- Concrete Factories ---
struct ModernFurnitureFactory : FurnitureFactory {
    unique_ptr<Chair> createChair() const override { return make_unique<ModernChair>(); }
    unique_ptr<Sofa> createSofa() const override { return make_unique<ModernSofa>(); }
    unique_ptr<CoffeeTable> createCoffeeTable() const override { return make_unique<ModernCoffeeTable>(); }
};

struct VictorianFurnitureFactory : FurnitureFactory {
    unique_ptr<Chair> createChair() const override { return make_unique<VictorianChair>(); }
    unique_ptr<Sofa> createSofa() const override { return make_unique<VictorianSofa>(); }
    unique_ptr<CoffeeTable> createCoffeeTable() const override { return make_unique<VictorianCoffeeTable>(); }
};

struct RoyalFurnitureFactory : FurnitureFactory {
    unique_ptr<Chair> createChair() const override { return make_unique<RoyalChair>(); }
    unique_ptr<Sofa> createSofa() const override { return make_unique<RoyalSofa>(); }
    unique_ptr<CoffeeTable> createCoffeeTable() const override { return make_unique<RoyalCoffeeTable>(); }
};

// --- Client Code ---
// Notice it only knows about FurnitureFactory, Chair, Sofa, and CoffeeTable.
void furnishRoom(const FurnitureFactory& factory) {
    auto chair = factory.createChair();
    auto sofa = factory.createSofa();
    auto table = factory.createCoffeeTable();

    chair->sitOn();
    sofa->lieOn();
    table->putCoffee();
}

int main() {
    cout << "--- Royal Living Room ---\n";
    RoyalFurnitureFactory royalFactory;
    furnishRoom(royalFactory);

    cout << "\n--- Modern Living Room ---\n";
    ModernFurnitureFactory modernFactory;
    furnishRoom(modernFactory);

    return 0;
}
