#pragma once
#include <Arduino.h>
#include <FS.h>
struct NotificationEntry {
  uint32_t magic, sequence, epoch, uptime;
  char title[64];
  char text[256];
  uint32_t checksum;
};
class NotificationStore {
public:
  static constexpr unsigned CAPACITY=100;
  ~NotificationStore();
  bool begin(fs::FS* fs=nullptr, const char* path="/meshquokka_notifications.v1");
  bool add(uint32_t epoch,const char* title,const char* text);
  unsigned count() const { return _count; }
  const NotificationEntry* at(unsigned newest) const;
  bool clear();
  bool flushOne();
  void loop();
  bool saveFailed() const { return _saveFailed; }
  bool ready() const { return _entries!=nullptr; }
  static bool selfTest();
  static bool persistenceTest(fs::FS& fs);
private:
  NotificationEntry* _entries=nullptr;
  uint8_t _order[CAPACITY]={};
  bool _dirty[CAPACITY]={};
  unsigned _count=0;
  uint32_t _nextSequence=1, _saveAt=0;
  fs::FS* _fs=nullptr;
  const char* _path=nullptr;
  bool _saveFailed=false;
  static uint32_t checksum(const NotificationEntry& e);
  static bool valid(const NotificationEntry& e);
  void insert(unsigned slot);
};
