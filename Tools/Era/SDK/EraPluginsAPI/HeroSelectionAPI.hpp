#pragma once
// Include after H3API/Win32. Game UI thread only; no STL or ownership across DLLs.
namespace hero_selection
{
constexpr int Version=1, NativeHeroCount=156, MaxHeroCount=32768;
using CanSelect=BOOL (__stdcall *)(h3::H3SelectScenarioDialog *,int player,int hero);
#pragma pack(push,4)
struct Tables
{
    int version=Version;
    h3::H3HeroInfo *heroes=nullptr;
    int heroCount=0;
    h3::H3HeroType *classes=nullptr;
    int classCount=0;
    signed char *owners=nullptr;
    h3::H3Bitfield *hireMasks=nullptr;
    h3::H3Hero *instances=nullptr;
    int stateCount=0;
    CanSelect canSelect=nullptr;
};
struct BanMask {const unsigned char *data=nullptr;int count=0;};
#pragma pack(pop)
static_assert(sizeof(Tables)==40,"Hero tables Win32 ABI");
static_assert(sizeof(BanMask)==8,"Hero ban mask Win32 ABI");
using GetTables=BOOL (__stdcall *)(Tables *,int size);
using RegisterProvider=BOOL (__stdcall *)(GetTables);
using GetBans=BOOL (__stdcall *)(BanMask *,int size);
inline bool Valid(const Tables &t)
{
    return t.version==Version&&t.heroCount>=0&&t.heroCount<=MaxHeroCount&&(!t.heroCount||t.heroes)&&
        t.classCount>=0&&t.classCount<=MaxHeroCount&&(!t.classCount||t.classes)&&
        t.stateCount>=0&&t.stateCount<=t.heroCount;
}
inline Tables NativeTables()
{
    Tables t;
    t.heroes=h3::H3HeroInfo::Get();t.heroCount=static_cast<int>(h3::H3HeroCount::Get());
    t.classes=h3::H3HeroType::Get();t.classCount=static_cast<int>(P_TownCount)*2;
    auto *game=h3::H3Main::Get();
    if(game)
    {
        // Extenders patch the game-relative displacements of these indexed accesses.
        const auto base=reinterpret_cast<UINT_PTR>(game);
        const auto *ownerCheck=reinterpret_cast<const BYTE*>(0x583CE8); // cmp [esi+edx+disp32], -1
        const auto *hireMask=reinterpret_cast<const BYTE*>(0x4868F8);   // lea edi, [edx+ecx*4+disp32]
        const auto *instance=reinterpret_cast<const BYTE*>(0x40247D);   // lea esi, [eax+edx*2+disp32]
        t.owners=game->heroOwner;
        t.hireMasks=game->heroMayBeHiredBy;
        t.instances=game->heroes;
        if(ownerCheck[0]==0x80&&ownerCheck[1]==0xBC&&ownerCheck[2]==0x16&&ownerCheck[7]==0xFF)
            t.owners=reinterpret_cast<signed char*>(base+h3::ValueAt<UINT32>(0x583CEB));
        if(hireMask[0]==0x8D&&hireMask[1]==0xBC&&hireMask[2]==0x8A)
            t.hireMasks=reinterpret_cast<h3::H3Bitfield*>(base+h3::ValueAt<UINT32>(0x4868FB));
        if(instance[0]==0x8D&&instance[1]==0xB4&&instance[2]==0x50)
            t.instances=reinterpret_cast<h3::H3Hero*>(base+h3::ValueAt<UINT32>(0x402480));
        t.stateCount=t.heroCount;
        if(t.stateCount>NativeHeroCount&&(t.owners==game->heroOwner||
            t.hireMasks==game->heroMayBeHiredBy||t.instances==game->heroes))
            t.stateCount=NativeHeroCount;
    }
    return Valid(t)?t:Tables{};
}
// Providers fill every field; NativeTables() is a convenient starting view.
// Tables and callbacks must be side-effect-free while a selection is evaluated.
// A provider must not call ReadTables() recursively. Unregister before unloading.
inline Tables ReadTables()
{
    const auto module=GetModuleHandleA("RMG_CustomizeObjectProperties.era");
    static HMODULE previous=nullptr;static GetTables get=nullptr;
    if(module!=previous){previous=module;get=module?reinterpret_cast<GetTables>(GetProcAddress(module,"RMG_GetHeroTables")):nullptr;}
    if(!get)return NativeTables();
    Tables t;return get(&t,sizeof(t))&&Valid(t)?t:Tables{};
}
inline BOOL SetTablesProvider(GetTables provider)
{
    const auto module=GetModuleHandleA("RMG_CustomizeObjectProperties.era");
    const auto set=module?reinterpret_cast<RegisterProvider>(GetProcAddress(module,"RMG_RegisterHeroTablesProvider")):nullptr;
    return set?set(provider):FALSE;
}
inline BanMask ReadBans()
{
    const auto module=GetModuleHandleA("ERA_OptionsMenu.era");
    static HMODULE previous=nullptr;static GetBans get=nullptr;
    if(module!=previous){previous=module;get=module?reinterpret_cast<GetBans>(GetProcAddress(module,"EraOptions_GetHeroBanMask")):nullptr;}
    BanMask bans;
    if(!get||!get(&bans,sizeof(bans))||bans.count<0||bans.count>MaxHeroCount||(!bans.data&&bans.count))return {};
    return bans;
}
inline bool ValidId(const Tables &t,int id){return id>=0&&id<t.heroCount;}
inline bool Banned(const BanMask &bans,int id){return id>=0&&id<bans.count&&bans.data&&bans.data[id]!=0;}
inline bool ProviderAllows(const Tables &t,h3::H3SelectScenarioDialog *dlg,int player,int id)
{
    if(!t.canSelect)return true;
    try{return t.canSelect(dlg,player,id)!=FALSE;}catch(...){return false;}
}
inline int Town(const Tables &t,int id)
{
    if(!ValidId(t,id))return -1;
    const int cls=t.heroes[id].heroClass;
    return cls>=0&&cls<t.classCount?t.classes[cls].townType:-1;
}
inline bool Allowed(const Tables &t,const BanMask &bans,int id,bool randomMap,bool expansion,
    const h3::H3Bitfield *mask=nullptr,int words=0)
{
    if(!ValidId(t,id)||Banned(bans,id))return false;
    if(!randomMap)return true; // Authored maps may explicitly enable campaign heroes.
    const auto &hero=t.heroes[id];
    if(hero.campaignHero||!(expansion?hero.expansionHero:hero.roeHero))return false;
    bool hasMask=false;
    for(int i=0;mask&&i<words;++i)hasMask|=mask[i].Get()!=0;
    // Bits 156..159 are padding in the native 5-word header, not extra heroes.
    return !hasMask||id>=NativeHeroCount||id/32>=words||mask[id/32].GetState(id%32);
}
}
