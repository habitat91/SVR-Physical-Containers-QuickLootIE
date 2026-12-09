#pragma once
// Bridge between SVRPhysicalContainers and QuickLoot IE.
// Include AFTER "RE/Skyrim.h". Rename the include below to match the API header you saved.
#include "QuickLootAPI.h"
#include <algorithm>
#include <mutex>
#include <unordered_set>
#include <vector>

namespace QLBridge {
 inline bool ready=false;
 inline std::mutex lock;                                   // guards `open` only; never held while calling QuickLoot
 inline std::vector<RE::ObjectRefHandle> open;             // containers whose drawer/lid is physically open
 inline const std::unordered_set<RE::FormID>* supportedBases=nullptr;

 // QuickLoot calls this before showing its menu for ANY container.
 // Veto only our own containers that are not currently open; everything else is untouched.
 inline void OnOpening(QuickLoot::API::OpeningLootMenuEvent* e){
  if(!e || !supportedBases)return;
  auto ref=e->container.get();if(!ref)return;
  auto base=ref->GetBaseObject();
  if(!base || !supportedBases->contains(base->GetFormID()))return;
  std::lock_guard g(lock);
  for(auto& h:open)if(h==e->container)return;              // open: let QuickLoot show
  e->result=QuickLoot::API::HandleResult::kStop;           // closed: hide it
 }

 // Call once at kDataLoaded, after `supported` is filled.
 inline bool Init(const std::unordered_set<RE::FormID>& supported){
  supportedBases=&supported;
  ready=QuickLoot::API::QuickLootAPI::Init("SVRPhysicalContainers",QuickLoot::API::ApiVersion::kV20);
  if(ready)QuickLoot::API::QuickLootAPI::RegisterOpeningLootMenuHandler(OnOpening);
  return ready;
 }

 inline std::vector<RE::ObjectRefHandle> OpenHandles(){std::lock_guard g(lock);return open;}

 // Mark open BEFORE forcing, or our own veto would block the menu we just asked for.
 inline void Open(RE::ObjectRefHandle h){
  {std::lock_guard g(lock);bool found=false;for(auto& x:open)if(x==h){found=true;break;}if(!found)open.push_back(h);}
  QuickLoot::API::QuickLootAPI::ForceCurrentContainer(h);
 }

 // If another drawer is still open, switch to it instead of hiding the menu.
 inline void Close(RE::ObjectRefHandle h){
  RE::ObjectRefHandle next;bool haveNext=false;
  {
   std::lock_guard g(lock);
   open.erase(std::remove(open.begin(),open.end(),h),open.end());
   if(!open.empty()){next=open.back();haveNext=true;}
  }
  if(haveNext)QuickLoot::API::QuickLootAPI::ForceCurrentContainer(next);
  else{QuickLoot::API::QuickLootAPI::ClearForcedContainer();QuickLoot::API::QuickLootAPI::CloseLootMenu();}
 }

 inline void CloseAll(){
  if(!ready)return;
  {std::lock_guard g(lock);open.clear();}
  QuickLoot::API::QuickLootAPI::ClearForcedContainer();
  QuickLoot::API::QuickLootAPI::CloseLootMenu();
 }
}
