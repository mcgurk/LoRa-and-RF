#pragma once
#include <map>
#include <cmath>
#include <cstdio>
#include <string>
#include "esphome/components/mqtt/mqtt_client.h"
#include "esphome/components/time/real_time_clock.h"

namespace lora_dynamic {
using namespace esphome;
struct Client {
  uint32_t seq=0, last=0, received=0, lost=0, duplicates=0, restarts=0;
  float period=0, values[6]={NAN,NAN,NAN,NAN,NAN,NAN};
  bool seen[6]={}, announced[15]={};
  bool online=false;
  std::string timestamp;
};
static std::map<uint32_t, Client> clients;
static uint32_t rx=0, valid=0, crc_errors=0, length_errors=0, version_errors=0, capacity_errors=0;
static constexpr size_t MAX_CLIENTS=32;
static constexpr uint32_t INITIAL_TIMEOUT=1800;
static const char *keys[]={"voltage","current","temperature","humidity","rssi","snr","sequence","received","lost","duplicates","restarts","interval","age","last_rx","online"};
static const char *names[]={"Voltage","Current","Temperature","Humidity","RSSI","SNR","Sequence","Received packets","Estimated lost packets","Duplicate packets","Sequence restarts","Estimated interval","Last RX age","Last RX","Online"};
static const char *units[]={"V","mA","°C","%","dBm","dB","","","","","","s","s","",""};
static const char *classes[]={"voltage","current","temperature","humidity","signal_strength","","","","","","","duration","duration","timestamp","connectivity"};
static std::string chip_name(uint32_t chip) { char b[7]; snprintf(b,sizeof(b),"%06X",(unsigned)chip); return b; }
static std::string base(uint32_t chip) { return "lora/"+chip_name(chip); }
static bool publish(const std::string &topic,const std::string &value,bool retain=true) {
  auto *m=mqtt::global_mqtt_client; return m && m->is_connected() && m->publish(topic,value,1,retain);
}
static bool discover(uint32_t chip,Client &c,int i) {
  if(c.announced[i]) return true;
  std::string n=chip_name(chip), b=base(chip), k=keys[i];
  std::string p="{\"name\":\""+std::string(names[i])+"\",\"unique_id\":\"lora_"+n+"_"+k+"\",\"state_topic\":\""+b+"/"+k+"\",\"device\":{\"identifiers\":[\"lora_"+n+"\"],\"name\":\"LoRa "+n+"\",\"manufacturer\":\"DIY\",\"model\":\"LoRa v1\"},\"availability_topic\":\"lora-bridge/status\"";
  if(i<6) p+=",\"state_class\":\"measurement\",\"availability\":[{\"topic\":\"lora-bridge/status\"},{\"topic\":\""+b+"/online\",\"payload_available\":\"ON\",\"payload_not_available\":\"OFF\"}],\"availability_mode\":\"all\"";
  // Use only one availability representation for measurements.
  if(i<6) { auto pos=p.find(",\"availability_topic\""); auto end=p.find(",\"state_class\"",pos); p.erase(pos,end-pos); }
  if(*units[i]) p+=",\"unit_of_measurement\":\""+std::string(units[i])+"\"";
  if(*classes[i]) p+=",\"device_class\":\""+std::string(classes[i])+"\"";
  if(i>=7 && i<=10) p+=",\"state_class\":\"total_increasing\"";
  if(i>=4) p+=",\"entity_category\":\"diagnostic\"";
  p+="}";
  c.announced[i]=publish("homeassistant/"+std::string(i==14?"binary_sensor":"sensor")+"/lora_"+n+"/"+k+"/config",p);
  return c.announced[i];
}
static void state(uint32_t chip,Client &c,int i,const std::string &v) { if(discover(chip,c,i)) publish(base(chip)+"/"+keys[i],v); }
static std::string number(float v,int decimals=2) { if(!std::isfinite(v)) return "None"; char b[32]; snprintf(b,sizeof(b),"%.*f",decimals,(double)v); return b; }
static void update(uint32_t chip,Client &c,bool full) {
  uint32_t age=(uint32_t)(millis()-c.last)/1000;
  float timeout=c.period>0?std::max(95.0f,c.period*3+15):INITIAL_TIMEOUT;
  c.online=age<timeout;
  state(chip,c,14,c.online?"ON":"OFF");
  state(chip,c,12,std::to_string(age));
  if(!full) return;
  for(int i=0;i<6;i++) if(c.seen[i]) state(chip,c,i,number(c.values[i],i==0?3:(i==1||i>=4?1:2)));
  state(chip,c,6,std::to_string(c.seq)); state(chip,c,7,std::to_string(c.received));
  state(chip,c,8,std::to_string(c.lost)); state(chip,c,9,std::to_string(c.duplicates)); state(chip,c,10,std::to_string(c.restarts));
  if(c.period>0) state(chip,c,11,number(c.period,1));
  if(!c.timestamp.empty()) state(chip,c,13,c.timestamp);
}
static void reconnect() { for(auto &kv:clients) { for(bool &a:kv.second.announced) a=false; update(kv.first,kv.second,true); } }
static void tick() { for(auto &kv:clients) update(kv.first,kv.second,false); }
static void receive(const std::vector<uint8_t>& x,float rssi,float snr,esphome::ESPTime utc) {
  rx++;
  if(x.size()!=20) { length_errors++; return; }
  auto g16=[&](int i){return uint16_t(x[i]|(uint16_t(x[i+1])<<8));};
  auto g32=[&](int i){return uint32_t(x[i])|(uint32_t(x[i+1])<<8)|(uint32_t(x[i+2])<<16)|(uint32_t(x[i+3])<<24);};
  uint32_t crc=0xffffffffUL;
  for(int i=0;i<16;i++){crc^=x[i];for(int j=0;j<8;j++)crc=(crc>>1)^((crc&1)?0xedb88320UL:0);}
  if((crc^0xffffffffUL)!=g32(16)){crc_errors++;ESP_LOGW("lora_rx","CRC32 FAIL");return;}
  if(x[0]!=1){version_errors++;return;}
  uint32_t chip=uint32_t(x[1])|(uint32_t(x[2])<<8)|(uint32_t(x[3])<<16), seq=g32(4), now=millis();
  auto it=clients.find(chip);
  if(it==clients.end()){if(clients.size()>=MAX_CLIENTS){capacity_errors++;return;}it=clients.emplace(chip,Client{}).first;ESP_LOGI("lora_rx","New client %06X",(unsigned)chip);}
  auto &c=it->second;
  if(c.received){uint32_t delta=seq-c.seq;
    if(delta==0){c.duplicates++;update(chip,c,true);return;}
    if(delta<0x80000000UL){if(delta>1)c.lost+=delta-1;float sample=(uint32_t)(now-c.last)/1000.0f/delta;if(sample>=1 && sample<=86400)c.period=c.period>0?0.7f*c.period+0.3f*sample:sample;}
    else {c.restarts++;c.period=0;}
  }
  c.seq=seq;c.last=now;c.received++;valid++;
  uint16_t v=g16(8),a=g16(10),t=g16(12),h=g16(14);
  c.values[0]=v==0xffff?NAN:v/1000.0f;
  c.values[1]=a==0x7fff?NAN:int16_t(a)/10.0f;
  c.values[2]=t==0x7fff?NAN:int16_t(t)/100.0f;
  if(c.values[2]<-40 || c.values[2]>85)c.values[2]=NAN;
  c.values[3]=h>10000?NAN:h/100.0f;c.values[4]=rssi;c.values[5]=snr;
  for(int i=0;i<6;i++)if(std::isfinite(c.values[i]))c.seen[i]=true;
  if(utc.is_valid())c.timestamp=utc.strftime("%Y-%m-%dT%H:%M:%SZ");else c.timestamp.clear();
  ESP_LOGI("lora_rx","CRC32 PASS: %06X seq=%lu RSSI=%.1f SNR=%.1f",(unsigned)chip,(unsigned long)seq,rssi,snr);
  update(chip,c,true);
}
}
