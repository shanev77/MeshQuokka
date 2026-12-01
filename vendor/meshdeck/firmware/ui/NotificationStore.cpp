#include "NotificationStore.h"
#include <esp_heap_caps.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
static constexpr uint32_t NOTIFICATION_MAGIC=0x4d514e31;
NotificationStore::~NotificationStore() { free(_entries); }
uint32_t NotificationStore::checksum(const NotificationEntry& e) {
  uint32_t h=2166136261u;
  const uint8_t* p=reinterpret_cast<const uint8_t*>(&e);
  for(unsigned i=0;i<offsetof(NotificationEntry,checksum);i++) h=(h^p[i])*16777619u;
  return h;
}
bool NotificationStore::valid(const NotificationEntry& e) {
  return e.magic==NOTIFICATION_MAGIC && e.sequence && e.title[63]==0 && e.text[255]==0 && e.checksum==checksum(e);
}
void NotificationStore::insert(unsigned slot) {
  for(unsigned i=0;i<_count;i++) if(_order[i]==slot) {
    for(unsigned j=i+1;j<_count;j++) _order[j-1]=_order[j];
    --_count; break;
  }
  unsigned pos=0;
  while(pos<_count && _entries[_order[pos]].sequence>_entries[slot].sequence) ++pos;
  for(unsigned i=_count;i>pos;i--) _order[i]=_order[i-1];
  _order[pos]=slot; ++_count;
}
bool NotificationStore::begin(fs::FS* fs,const char* path) {
  if(_entries) return false;
  _entries=(NotificationEntry*)heap_caps_calloc(CAPACITY,sizeof(NotificationEntry),MALLOC_CAP_SPIRAM);
  if(!_entries) return false;
  _fs=fs;_path=path;
  if(fs) {
    File f=fs->open(path,"r");
    if(f) {
      for(unsigned slot=0;slot<CAPACITY;slot++) {
        auto& e=_entries[slot];
        if(f.read((uint8_t*)&e,sizeof(e))!=sizeof(e)) break;
        if(valid(e) && (e.sequence-1)%CAPACITY==slot) {
          insert(slot);
          if(e.sequence>=_nextSequence) _nextSequence=e.sequence+1;
        }
      }
      f.close();
    }
  }
  return true;
}
bool NotificationStore::add(uint32_t epoch,const char* title,const char* text) {
  if(!_entries || !_nextSequence) return false;
  unsigned slot=(_nextSequence-1)%CAPACITY;
  auto& e=_entries[slot]; memset(&e,0,sizeof(e));
  e.magic=NOTIFICATION_MAGIC;e.sequence=_nextSequence++;e.epoch=epoch;e.uptime=millis()/1000;
  snprintf(e.title,sizeof(e.title),"%s",title?title:"");
  snprintf(e.text,sizeof(e.text),"%s",text?text:"");
  for(char* p=e.title;*p;p++) if((uint8_t)*p<32 || (uint8_t)*p>126) *p=' ';
  for(char* p=e.text;*p;p++) if(((uint8_t)*p<32 && *p!='\n') || (uint8_t)*p>126) *p=' ';
  e.checksum=checksum(e);insert(slot);_dirty[slot]=true;
  if(!_saveAt) _saveAt=millis()+2000;
  return true;
}
const NotificationEntry* NotificationStore::at(unsigned newest) const {
  return _entries && newest<_count ? &_entries[_order[newest]] : nullptr;
}
bool NotificationStore::flushOne() {
  if(!_fs) {memset(_dirty,0,sizeof(_dirty));return true;}
  for(unsigned i=0;i<_count;i++) {
    unsigned slot=_order[_count-1-i];
    if(!_dirty[slot]) continue;
    bool existed=_fs->exists(_path);
    File f=_fs->open(_path,existed?"r+":"w");
    // Arduino VFS may leave stat size unset for a newly-created empty file.
    size_t end=(f && existed)?f.size():0;
    if(f && end<slot*sizeof(NotificationEntry)) {
      NotificationEntry zero={};f.seek(end);
      while(end<slot*sizeof(NotificationEntry)) {
        size_t bytes=slot*sizeof(NotificationEntry)-end;if(bytes>sizeof(zero))bytes=sizeof(zero);
        if(f.write((const uint8_t*)&zero,bytes)!=bytes)break;end+=bytes;
      }
    }
    if(f)f.flush(); // Commit extension before SPIFFS seeks into the new range.
    bool sought=f && f.seek(slot*sizeof(NotificationEntry));
    size_t written=sought?f.write((const uint8_t*)&_entries[slot],sizeof(NotificationEntry)):0;
    bool ok=sought && written==sizeof(NotificationEntry);
    if(!ok)Serial.printf("[notifications] save failed slot=%u file=%d size=%u seek=%d written=%u errno=%d\n",slot,(bool)f,f?(unsigned)f.size():0,sought,(unsigned)written,errno);
    if(f) {f.flush();f.close();}
    _saveFailed=!ok;if(ok)_dirty[slot]=false;
    return ok;
  }
  return true;
}
void NotificationStore::loop() {
  if(_saveAt && int32_t(millis()-_saveAt)>=0) {
    flushOne();bool pending=false;for(bool dirty:_dirty) pending|=dirty;
    _saveAt=pending?millis()+(_saveFailed?10000:500):0;
  }
}
bool NotificationStore::clear() {
  if(_fs && _fs->exists(_path) && !_fs->remove(_path)) {_saveFailed=true;return false;}
  _count=0;_nextSequence=1;_saveAt=0;_saveFailed=false;
  memset(_dirty,0,sizeof(_dirty));
  if(_entries) memset(_entries,0,CAPACITY*sizeof(NotificationEntry));
  return true;
}
bool NotificationStore::selfTest() {
  NotificationStore s;if(!s.begin())return false;
  bool ok=s.count()==0;
  for(unsigned i=0;i<105;i++) ok &= s.add(1796000000+i,"Test","Complete notification text");
  ok &= s.count()==100 && s.at(0)->sequence==105 && s.at(99)->sequence==6 && !s.at(100);
  NotificationEntry e=*s.at(0);ok &= valid(e);e.text[0]^=1;ok &= !valid(e);
  ok &= s.clear() && s.count()==0 && !s.at(0);
  return ok;
}

// Dedicated scratch file only; never touches real notifications/chats/contacts.
bool NotificationStore::persistenceTest(fs::FS& fs) {
  const char* path="/mq-notification-selftest.tmp";
  if(fs.exists(path))fs.remove(path);bool ok=true;
  {
    NotificationStore s;ok=s.begin(&fs,path);
    for(unsigned i=0;i<105 && ok;i++)ok=s.add(1796000000+i,"Round-trip", "Full stored message");
    for(unsigned i=0;i<100 && ok;i++)ok=s.flushOne();
    Serial.printf("[notifytest] write=%d count=%u\n",ok,s.count());
  }
  {
    NotificationStore loaded;ok &= loaded.begin(&fs,path);
    Serial.printf("[notifytest] loaded=%u newest=%lu oldest=%lu\n",loaded.count(),loaded.count()?(unsigned long)loaded.at(0)->sequence:0,loaded.count()?(unsigned long)loaded.at(loaded.count()-1)->sequence:0);
    ok &= loaded.count()==100;
    if(loaded.count()==100)ok &= loaded.at(0)->sequence==105 && loaded.at(99)->sequence==6 && strcmp(loaded.at(0)->text,"Full stored message")==0;
    ok &= loaded.clear();
  }
  {NotificationStore empty;ok &= empty.begin(&fs,path) && empty.count()==0;}
  if(fs.exists(path))fs.remove(path);return ok;
}
