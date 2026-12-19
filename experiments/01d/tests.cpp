#include "policy.hpp"
#include <string_view>
using namespace explorer;
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string_view name = argv[1];
    if (name == "geometry") {
        Box m{-1920,-100,0,980};
        for (unsigned dpi : {96u,120u,144u,192u}) {
            auto b = strip(m, {-1920,-74,0,980}, dpi);
            if (!b || b->bottom != -74 + static_cast<int>(dpi/3) || !inside(*b,m)) return 1;
        }
        return strip(m,{0,-74,1920,980},96).has_value() || strip(m,{-10,979,0,980},96).has_value();
    }
    if (name == "generations") {
        Intent i;
        if (!i.begin() || i.begin()) return 1;
        auto previous = i.operation;
        ++i.shell;
        if (i.current(previous,0)) return 1;
        i.cancel();
        if (i.current(previous,i.shell) || i.current(i.operation,i.shell)) return 1;
        if (!i.begin() || i.current(previous,0)) return 1;
        i.cancel();
        if (registrationResult(true,i.current(previous,0))!=AfterNew::withdraw ||
            registrationResult(false,true)!=AfterNew::uncertain ||
            registrationResult(false,false)!=AfterNew::uncertain ||
            registrationResult(true,true)!=AfterNew::negotiate) return 1;
        for (int duplicate=0;duplicate<4;++duplicate) {
            if (invalidation(true,false,true,true)!=Change::ignore ||
                invalidation(false,true,false,false)!=Change::ignore) return 1;
        }
        return invalidation(true,false,true,false)!=Change::withdraw ||
               invalidation(true,false,false,true)!=Change::withdraw ||
               invalidation(true,true,false,true)!=Change::replaceShell;
    }
    if (name == "preflight") {
        Gate good{false,true,true,true,true,true,true,true,true};
        if (!good.permits()) return 1;
        for (auto field : {&Gate::safe,&Gate::instance,&Gate::session,&Gate::standard,&Gate::disposable,
                           &Gate::shell,&Gate::storage,&Gate::channel,&Gate::stable}) {
            auto gate = good;
            gate.*field = !static_cast<bool>(gate.*field);
            if (gate.permits()) return 1;
        }
        return 0;
    }
    return 2;
}
