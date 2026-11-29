#include "cursor.h"
#include <climits>
#include <iostream>
#include <stdexcept>

void Require(bool condition) {
    if (!condition) throw std::logic_error("Self-check failed");
}
template<class Action> bool Rejected(Action action) {
    try { action(); } catch (const std::exception&) { return true; }
    return false;
}
void CheckLifecycle() {
    const int before = Cursor::Live();
    {
        Cursor zero;
        Cursor value(10, 5, CursorKind::Vertical, 3, false);
        Cursor copy(value);
        Require(zero.x() == 1 && zero.y() == 1 && zero.size() == 1 && zero.visible());
        Require(copy.equal(value) && Cursor::Live() == before + 3);
        std::cout << "Default constructor: " << zero.toString() << '\n';
        std::cout << "Parameter constructor: " << value.toString() << '\n';
        std::cout << "Copy constructor: " << copy.toString() << '\n';
        std::cout << "Live objects in scope: " << Cursor::Live() - before << '\n';
        copy.ChangeX(11); copy.Restore();
        Require(value.x() == 10 && !value.visible() && copy.x() == 11 && copy.visible());
        Require(Rejected([] { Cursor invalid(0, 1, CursorKind::Horizontal, 1); }));
        Require(Cursor::Live() == before + 3);
        std::cout << "Copy independence and failed constructor: PASS\n";
    }
    Require(Cursor::Live() == before);
    std::cout << "Destructor self-check: PASS; 3 scope objects destroyed\n";
}
void CheckBehaviour() {
    Cursor c(10, 5, CursorKind::Horizontal, 3);
    c.ChangeX(12); c.ChangeY(7);
    c.ChangeKind(CursorKind::Vertical); c.ChangeSize(15);
    c.Hide(); c.Hide();
    Require(!c.visible() && c.x() == 12 && c.y() == 7);
    c.Restore(); c.Restore();
    Require(c.visible() && c.kind() == CursorKind::Vertical && c.size() == 15);
    const Cursor saved(c);
    Require(Rejected([&] { c.ChangeX(0); }) && c.equal(saved));
    Require(Rejected([&] { c.ChangeY(-1); }) && c.equal(saved));
    Require(Rejected([&] { c.ChangeKind(static_cast<CursorKind>(7)); }) && c.equal(saved));
    Require(Rejected([&] { c.ChangeSize(0); }) && c.equal(saved));
    Require(Rejected([&] { c.ChangeSize(16); }) && c.equal(saved));
    Require(Rejected([&] { c.MoveBy(-12, 1); }) && c.equal(saved));
    Cursor limit(INT_MAX, INT_MAX, CursorKind::Horizontal, 1);
    const Cursor oldLimit(limit);
    Require(Rejected([&] { limit.MoveBy(1, -1); }) && limit.equal(oldLimit));
    c.MoveBy(-2, 3);
    Require(c.x() == 10 && c.y() == 10 && !c.toString().empty());
    std::cout << "State, visibility, bounds and atomic movement checks: PASS\n";
}
int main() {
    try {
        CheckLifecycle();
        CheckBehaviour();
        Cursor c;
        std::cout << "Enter x y H/V size visible(0/1): "; c.Read();
        std::cout << "\nRead: "; c.Display();
        c.MoveBy(2, 3);
        std::cout << "Moved by (2,3): "; c.Display();
        c.ChangeKind(CursorKind::Vertical); c.ChangeSize(5);
        std::cout << "Changed kind and size: "; c.Display();
        c.Hide(); std::cout << "Hidden: "; c.Display();
        c.Restore(); std::cout << "Restored: "; c.Display();
        try { c.ChangeSize(16); }
        catch (const std::exception& e) { std::cout << "Expected error: " << e.what() << '\n'; }
        std::cout << "Self-checks: PASS\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
