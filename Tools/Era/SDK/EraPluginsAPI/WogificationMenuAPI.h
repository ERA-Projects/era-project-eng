#pragma once
// Version 1, Win32 stdcall. All buffers remain caller-owned; no STL crosses DLLs.
namespace wogification_menu
{
struct Entry
{
    char name[256], category[128];
    int type, subtype, participates[2], enabled[2];
};
// Group membership from the merged JSON, with editor overrides applied at read time.
struct Rule
{
    int group, object, role, rate, scaled, conditional;
};
using ReadRule = int (__stdcall *)(int index, Rule *rule, int size);
using Read = int (__stdcall *)(int index, Entry *entry, int size);
using Compatible = int (__stdcall *)(int source, int target);
using Save = int (__stdcall *)(const int *enabled, int count);
int __stdcall ReadEntry(int, Entry *, int);
int __stdcall ReadGroup(int, Rule *, int);
int __stdcall IsCompatible(int, int);
int __stdcall SaveTargets(const int *, int);
}
