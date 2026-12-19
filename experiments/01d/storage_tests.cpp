#include "native.hpp"
#include <objbase.h>
namespace explorer {bool storageTest(const std::wstring& file);}
int main() {
    GUID nonce{};
    wchar_t name[40]{};
    if(FAILED(CoCreateGuid(&nonce)) || !StringFromGUID2(nonce,name,40))return 1;
    // CTest runs in the 01D build directory. Never use the live recovery path.
    std::wstring file=std::wstring(L"journal-")+name+L".test";
    bool ok=explorer::storageTest(file);
    return DeleteFileW(file.c_str()) && ok?0:1;
}
