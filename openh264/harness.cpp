// Fuzzer du decodeur OpenH264, regle comme WhatsApp iOS 26.49 :
// parametres a zero, un seul fil, DecodeFrameNoDelay, un appel par image, tampon <= 460800 octets.
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <vector>
#include "codec_api.h"
#include "codec_app_def.h"
extern "C" size_t LLVMFuzzerMutate(uint8_t*, size_t, size_t);
typedef std::vector<uint8_t> B;
static std::vector<B> split(const uint8_t* d, size_t n){
  std::vector<B> v; size_t i=0,s=(size_t)-1;
  while(i+3<=n){ if(d[i]==0&&d[i+1]==0&&d[i+2]==1){ if(s!=(size_t)-1){size_t e=i; while(e>s&&d[e-1]==0)e--; v.emplace_back(d+s,d+e);} s=i+3;i+=3;} else i++; }
  if(s!=(size_t)-1&&s<n) v.emplace_back(d+s,d+n);
  return v; }
static bool vcl(const B&b){ if(b.empty())return false; int t=b[0]&31; return t==1||t==5||t==20; }
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data,size_t size){
  if(size<5||size>400000) return 0;
  ISVCDecoder* dec=nullptr; if(WelsCreateDecoder(&dec)||!dec) return 0;
  int lvl=WELS_LOG_QUIET; dec->SetOption(DECODER_OPTION_TRACE_LEVEL,&lvl);
  SDecodingParam p; memset(&p,0,sizeof p);
  if(dec->Initialize(&p)==0){
    B au; int calls=0;
    auto run=[&]{ if(au.empty())return; uint8_t* heap=(uint8_t*)malloc(au.size()); memcpy(heap,au.data(),au.size());
      unsigned char* o[3]={0,0,0}; SBufferInfo bi; memset(&bi,0,sizeof bi);
      dec->DecodeFrameNoDelay(heap,(int)au.size(),o,&bi);
      if(bi.iBufferStatus==1&&o[0]){ int w=bi.UsrData.sSystemBuffer.iWidth,h=bi.UsrData.sSystemBuffer.iHeight; volatile uint8_t x=0;
        for(int k=0;k<3;k++){int ww=k?w/2:w,hh=k?h/2:h,st=bi.UsrData.sSystemBuffer.iStride[k?1:0]; if(o[k]&&ww>0&&hh>0){x^=o[k][0];x^=o[k][(size_t)(hh-1)*st+ww-1];}} }
      free(heap); au.clear(); calls++; };
#ifdef TEMOIN
    for(auto&n:split(data,size)) if(n.size()==9&&(n[0]&31)==8){ volatile char*q=(volatile char*)malloc(4); q[4]=1; free((void*)q);}
#endif
    for(auto&n:split(data,size)){ static const uint8_t sc[4]={0,0,0,1}; au.insert(au.end(),sc,sc+4); au.insert(au.end(),n.begin(),n.end()); if(vcl(n)) run(); if(calls>48) break; }
    run(); dec->Uninitialize(); }
  WelsDestroyDecoder(dec); return 0; }
// --- mutations qui respectent la grammaire H.264
static uint32_t rs; static uint32_t rnd(){ rs^=rs<<13; rs^=rs>>17; rs^=rs<<5; return rs; }
static B unesc(const B&b){ B r; int z=0; for(uint8_t c:b){ if(z>=2&&c==3){z=0;continue;} r.push_back(c); z=c?0:z+1;} return r; }
static B esc(const B&b){ B r; int z=0; for(uint8_t c:b){ if(z>=2&&c<=3){r.push_back(3);z=0;} r.push_back(c); z=c?0:z+1;} return r; }
static void bitsOf(const B&b,std::vector<uint8_t>&v,size_t from){ for(size_t i=from;i<b.size();i++)for(int k=7;k>=0;k--)v.push_back((b[i]>>k)&1); }
static void ue(std::vector<uint8_t>&o,uint64_t v){ v++; int n=0; while((v>>(n+1)))n++; for(int i=0;i<n;i++)o.push_back(0); for(int i=n;i>=0;i--)o.push_back((v>>i)&1); }
static uint64_t pick(){ static const uint64_t s[]={0,1,2,3,4,7,8,15,16,31,32,33,63,64,127,128,255,256,1023,4095,65535,65536,0x7ffffffe,0x7fffffff,0x80000000u,0xfffffffeu}; return rnd()%4? s[rnd()%(sizeof s/8)] : rnd()>>(rnd()%32); }
static void header(B&n){ B r=unesc(n); if(r.size()<2)return; int t=r[0]&31; size_t h=(t==20||t==14)?4:1; if(r.size()<=h)return;
  size_t lim=(t==7||t==8||t==15)?r.size():(r.size()<h+40?r.size():h+40); B head(r.begin(),r.begin()+lim); std::vector<uint8_t> b; bitsOf(head,b,h);
  size_t pos=(t==7||t==15)&&rnd()%4?24:0; if(pos>=b.size())return; int k=rnd()%((t==8)?14:18);
  for(int i=0;i<k;i++){ if(rnd()%4==0){pos++;} else { size_t z=0; while(pos+z<b.size()&&!b[pos+z]&&z<32)z++; pos+=2*z+1; } if(pos>=b.size())return; }
  size_t z=0; while(pos+z<b.size()&&!b[pos+z]&&z<32)z++; size_t end=pos+2*z+1; if(end>b.size())return;
  std::vector<uint8_t> o(b.begin(),b.begin()+pos);
  if(rnd()%4==0){ o.push_back(!b[pos]); o.insert(o.end(),b.begin()+pos+1,b.end()); } else { ue(o,pick()); o.insert(o.end(),b.begin()+end,b.end()); }
  while(o.size()&7)o.push_back(0); B out(r.begin(),r.begin()+h); for(size_t i=0;i<o.size();i+=8){uint8_t c=0;for(int j=0;j<8;j++)c=c<<1|o[i+j];out.push_back(c);}
  out.insert(out.end(),r.begin()+lim,r.end()); n=esc(out); }
extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* d,size_t n,size_t max,unsigned seed){
  rs=seed|1; auto v=split(d,n); if(v.empty()) return LLVMFuzzerMutate(d,n,max);
  int k=1+rnd()%3; while(k--&&!v.empty()){ size_t i=rnd()%v.size(); switch(rnd()%10){
    case 0: v.insert(v.begin()+rnd()%(v.size()+1),B(v[i])); break;
    case 1: if(v.size()>1)v.erase(v.begin()+i); break;
    case 2: std::swap(v[i],v[rnd()%v.size()]); break;
    case 3: case 4: { B b=v[i]; size_t o=b.size(); b.resize(o+64); size_t m=LLVMFuzzerMutate(b.data(),o,b.size()); b.resize(m); if(m)v[i]=b; break; }
    case 5: if(!v[i].empty()){ static const uint8_t ty[]={0x67,0x68,0x65,0x41,0x6f,0x74,0x6e,0x01,0x66}; v[i][0]=ty[rnd()%9]; } break;
    default: { size_t j=i; if(rnd()%2) for(size_t q=0;q<v.size();q++){ size_t w=(i+q)%v.size(); int t=v[w].empty()?0:v[w][0]&31; if(t==7||t==8||t==15){j=w;break;} } header(v[j]); } } }
  B o; for(auto&x:v){ static const uint8_t sc[4]={0,0,0,1}; o.insert(o.end(),sc,sc+4); o.insert(o.end(),x.begin(),x.end()); }
  if(o.size()>max)o.resize(max); memcpy(d,o.data(),o.size()); return o.size(); }
