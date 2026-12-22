// Runs a game in the core without a screen, on a computer. host ROM --secs S [--save F] [--keys "t:MASKHEX:dur,..."] [--shot t1,t2,...] [--out PREFIX] [--codes codes.txt] [--watch ADDR,...] [--state-in F] [--state-out F (at the end)]
// Times are in emulated seconds, so the same script means the same at x1 and x2.
// Environment: REFRESH=1|2 ARM9X=1|2|4 or 0 (4 at 120 Hz, else 2), TH2D=0 (with NULL3D=2: draw the 2D on the emulator's thread), NOSKIP=1 (run through the time both CPUs wait), SUM=1 (print a checksum of every picture and of the sound)
// Built with -DPROFILE=ON it runs the JIT and records which code runs to LLVM_PROFILE_FILE; NULL3D=1 leaves the software 3D renderer out, NULL3D=2 also draws the 2D as for OpenGL (see tools/pgo)
#include "NDS.h"
#include "NDSCart.h"
#include "GPU.h"
#include "SPU.h"
#include "Args.h"
#include "Savestate.h"
#include "Platform.h"
#include "ARCodeFile.h"
#include <cstdarg>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <map>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>
using namespace melonDS;
static int Env(const char* n,int d){const char*v=getenv(n);return v?atoi(v):d;}
namespace melonDS::Platform {
u32 RequestedDisplayRefresh(){return Env("REFRESH",0);} static u32 Now=1; void SetDisplayRefresh(u32 r){Now=r;} u32 RequestedARM9Speed(u32 r){int x=Env("ARM9X",1);return x?x:r==2?4:2;} bool Wants2DThread(){return Env("TH2D",1);}
void SignalStop(StopReason r,void*){printf("STOP %d\n",(int)r);}
std::string GetLocalFilePath(const std::string&f){return f;}
FileHandle* OpenFile(const std::string&,FileMode){return nullptr;} FileHandle* OpenLocalFile(const std::string&,FileMode){return nullptr;}
bool FileExists(const std::string&){return false;} bool LocalFileExists(const std::string&){return false;}
bool CheckFileWritable(const std::string&){return false;} bool CheckLocalFileWritable(const std::string&){return false;}
bool CloseFile(FileHandle*){return true;} bool IsEndOfFile(FileHandle*){return true;} bool FileReadLine(char*,int,FileHandle*){return false;}
bool FileSeek(FileHandle*,s64,FileSeekOrigin){return false;} void FileRewind(FileHandle*){} u64 FileRead(void*,u64,u64,FileHandle*){return 0;}
bool FileFlush(FileHandle*){return true;} u64 FileWrite(const void*,u64,u64,FileHandle*){return 0;} u64 FileWriteFormatted(FileHandle*,const char*,...){return 0;} u64 FileLength(FileHandle*){return 0;}
u64 FilePosition(FileHandle*){return 0;}
void Log(LogLevel l,const char*f,...){if(l<LogLevel::Warn)return;va_list a;va_start(a,f);vfprintf(stderr,f,a);va_end(a);}
struct Thread{std::thread t;}; Thread* Thread_Create(std::function<void()> f){return new Thread{std::thread(f)};} void Thread_Free(Thread*t){if(t->t.joinable())t->t.detach();delete t;} void Thread_Wait(Thread*t){t->t.join();}
struct Semaphore{std::mutex m;std::condition_variable c;int n=0;}; Semaphore*Semaphore_Create(){return new Semaphore;} void Semaphore_Free(Semaphore*s){delete s;} void Semaphore_Reset(Semaphore*s){std::lock_guard l(s->m);s->n=0;}
void Semaphore_Wait(Semaphore*s){std::unique_lock l(s->m);s->c.wait(l,[&]{return s->n>0;});s->n--;} bool Semaphore_TryWait(Semaphore*s,int ms){std::unique_lock l(s->m);if(!s->c.wait_for(l,std::chrono::milliseconds(ms),[&]{return s->n>0;}))return false;s->n--;return true;}
void Semaphore_Post(Semaphore*s,int c){{std::lock_guard l(s->m);s->n+=c;}s->c.notify_all();}
struct Mutex{std::mutex m;}; Mutex*Mutex_Create(){return new Mutex;} void Mutex_Free(Mutex*m){delete m;} void Mutex_Lock(Mutex*m){m->m.lock();} void Mutex_Unlock(Mutex*m){m->m.unlock();} bool Mutex_TryLock(Mutex*m){return m->m.try_lock();}
void Sleep(u64 us){std::this_thread::sleep_for(std::chrono::microseconds(us));}
u64 GetMSCount(){return 0;} u64 GetUSCount(){return 0;}
void WriteNDSSave(const u8*,u32,u32,u32,void*){} void WriteGBASave(const u8*,u32,u32,u32,void*){} void WriteFirmware(const Firmware&,u32,u32,void*){} void WriteDateTime(int,int,int,int,int,int,void*){}
void MP_Begin(void*){} void MP_End(void*){} int MP_SendPacket(u8*,int,u64,void*){return 0;} int MP_RecvPacket(u8*,u64*,void*){return 0;} int MP_SendCmd(u8*,int,u64,void*){return 0;} int MP_SendReply(u8*,int,u64,u16,void*){return 0;} int MP_SendAck(u8*,int,u64,void*){return 0;} int MP_RecvHostPacket(u8*,u64*,void*){return 0;} u16 MP_RecvReplies(u8*,u64,u16,void*){return 0;}
int Net_SendPacket(u8*,int,void*){return 0;} int Net_RecvPacket(u8*,void*){return 0;} void Camera_Start(int,void*){} void Camera_Stop(int,void*){} void Camera_CaptureFrame(int,u32*,int,int,bool,void*){}
void Mic_Start(void*){} void Mic_Stop(void*){} int Mic_ReadInput(s16*,int,void*){return 0;}
AACDecoder*AAC_Init(){return nullptr;} void AAC_DeInit(AACDecoder*){} bool AAC_Configure(AACDecoder*,int,int){return false;} bool AAC_DecodeFrame(AACDecoder*,const void*,int,void*,int){return false;}
bool Addon_KeyDown(KeyType,void*){return false;} void Addon_RumbleStart(u32,void*){} void Addon_RumbleStop(void*){} float Addon_MotionQuery(MotionQueryType,void*){return 0;}
DynamicLibrary*DynamicLibrary_Load(const char*){return nullptr;} void DynamicLibrary_Unload(DynamicLibrary*){} void*DynamicLibrary_LoadFunction(DynamicLibrary*,const char*){return nullptr;}
}
static std::vector<double> Nums(const std::string&s){std::vector<double>r;std::stringstream q(s);std::string x;while(getline(q,x,','))r.push_back(atof(x.c_str()));return r;}
#ifdef PROFILE
#include "GPU3D_Soft.h"
extern "C" int __llvm_profile_write_file(void);
struct Null3D:SoftRenderer{void RenderFrame(GPU&)override{} void VCount144(GPU&)override{} void RestartFrame(GPU&)override{}};
struct NullGL:Renderer3D{NullGL():Renderer3D(true){} u32 line[1024]{}; void Reset(GPU&)override{} void RenderFrame(GPU&)override{} u32*GetLine(int)override{return line;}};
#endif
int main(int c,char**v){
 std::map<std::string,std::string> o; for(int i=2;i+1<c;i+=2)o[v[i]]=v[i+1];
 std::ifstream f(v[1],std::ios::binary); std::vector<u8> rom((std::istreambuf_iterator<char>(f)),{});
 NDSArgs a; a.JIT=std::nullopt;
#ifdef PROFILE
 a.JIT=JITArgs{};
#endif
 auto nds=std::make_unique<NDS>(std::move(a),nullptr);
 NDSCart::NDSCartArgs ca; if(o.count("--save")){std::ifstream s(o["--save"],std::ios::binary);std::vector<u8> d((std::istreambuf_iterator<char>(s)),{});ca.SRAMLength=d.size();ca.SRAM=std::make_unique<u8[]>(d.size());memcpy(ca.SRAM.get(),d.data(),d.size());}
#ifdef PROFILE
 if(Env("NULL3D",0)==2)nds->SetRenderer3D(std::make_unique<NullGL>());else if(Env("NULL3D",0))nds->SetRenderer3D(std::make_unique<Null3D>());
#endif
 nds->SetNDSCart(NDSCart::ParseROM(rom.data(),rom.size(),nullptr,std::move(ca)));
 nds->Reset(); nds->SetupDirectBoot("game.nds");  nds->Start(); nds->SkipsHaltedTime=!Env("NOSKIP",0); const bool sum=Env("SUM",0); u64 hash=1469598103934665603ull; const auto Mix=[&](const void*p,size_t n){const u32*q=(const u32*)p;for(size_t i=0;i<n/4;i++)hash=(hash^q[i])*1099511628211ull;};
 if(o.count("--codes")){std::ifstream q(o["--codes"]);std::string l;ARCode code{};code.Enabled=true;while(getline(q,l)){u32 x,y;if(l.empty()||l[0]=='#'||sscanf(l.c_str(),"%x %x",&x,&y)!=2)continue;code.Code.push_back(x);code.Code.push_back(y);}nds->AREngine.Cheats.push_back(code);}
 if(o.count("--state-in")){std::ifstream q(o["--state-in"],std::ios::binary);std::vector<u8> d((std::istreambuf_iterator<char>(q)),{});Savestate st(d.data(),(u32)d.size(),false);printf("state in: %d\n",(int)nds->DoSavestate(&st));}
 double R=Env("REFRESH",0),secs=atof(o["--secs"].c_str()); auto shots=Nums(o["--shot"]); size_t si=0,di=0; auto dumps=Nums(o["--dump"]);
 struct K{double t;u32 m;double d;}; std::vector<K> ks; {std::stringstream q(o["--keys"]);std::string x;while(getline(q,x,',')){K k;sscanf(x.c_str(),"%lf:%x:%lf",&k.t,&k.m,&k.d);ks.push_back(k);}}
 std::vector<u32> w;{std::stringstream q(o["--watch"]);std::string x;while(getline(q,x,','))w.push_back(strtoul(x.c_str(),0,16));}
 long samples=0,lag=0; double energy=0; std::vector<u32> prev(256*192*2); long same=0,frames=0,wsame=0,wn=0; auto t0=std::chrono::steady_clock::now();
 FILE*wav=o.count("--wav")?fopen(o["--wav"].c_str(),"wb"):nullptr;
 double rep=atof(getenv("REP")?getenv("REP"):"5"),nextrep=rep,clock_=0; long fast=0,fr0=0,fa0=0;
 for(;;){ double t=clock_;if(t>=secs)break; u32 m=0xFFF; bool touch=false; for(auto&k:ks)if(t>=k.t&&t<k.t+k.d){ if(k.m&0x80000000u){nds->TouchScreen((k.m>>8)&0xFF,k.m&0xFF);touch=true;} else m&=~k.m; }
  if(!touch)nds->ReleaseScreen(); nds->SetKeyMask(m); nds->RunFrame(); frames++; clock_+=1/(59.8260982880808*Platform::Now); if(Platform::Now==2)fast++; lag=nds->NumLagFrames;
  s16 b[8192]; int n; while((n=nds->SPU.ReadOutput(b,4096))>0){samples+=n; if(sum)Mix(b,4*n); if(wav)fwrite(b,4,n,wav);}
  int fb=nds->GPU.FrontBuffer; auto*A=nds->GPU.Framebuffer[fb][0].get(),*B=nds->GPU.Framebuffer[fb][1].get();
  bool eq=!memcmp(prev.data(),A,256*192*4)&&!memcmp(prev.data()+256*192,B,256*192*4); same+=eq; wsame+=eq; wn++; if(sum){Mix(A,256*192*4);Mix(B,256*192*4);if(frames%600==0)printf("S %ld %016llx\n",frames,(unsigned long long)hash);} memcpy(prev.data(),A,256*192*4);memcpy(prev.data()+256*192,B,256*192*4);
  for(auto x:w)printf("W %.4f %08X %d\n",t,x,(int)nds->ARM9Read32(x));
  for(;di<dumps.size()&&t>=dumps[di];di++){char p[300];snprintf(p,300,"%s_%05.1f.ram",o["--out"].c_str(),dumps[di]);FILE*g=fopen(p,"wb");fwrite(nds->MainRAM,1,0x400000,g);fclose(g);}
  if(si<shots.size()&&t>=shots[si]){char p[300];snprintf(p,300,"%s_%05.1f.ppm",o["--out"].c_str(),shots[si]);FILE*g=fopen(p,"wb");fprintf(g,"P6 256 384 255\n");for(u32 x:prev){u8 q[3]={u8(x>>16),u8(x>>8),u8(x)};fwrite(q,3,1,g);}fclose(g);si++;}
  if(clock_>=nextrep){printf("t %5.2f  images %.1f a second, that change %.1f, at 120 Hz %.0f%%\n",nextrep,(frames-fr0)/rep,(wn-wsame)/rep,100.0*(fast-fa0)/(frames-fr0));wsame=wn=0;nextrep+=rep;fr0=frames;fa0=fast;}
 }
 if(o.count("--state-out")){Savestate st;nds->DoSavestate(&st);st.Finish();FILE*g=fopen(o["--state-out"].c_str(),"wb");fwrite(st.Buffer(),1,st.Length(),g);fclose(g);}
 double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();
 printf("refresh x%g arm9 x%d: %ld frames for %.1f s of console time, %.3f s by its clock; sound %ld samples (%.1f a second); no-input frames %ld; took %.1f s\n",R,Env("ARM9X",1),frames,secs,(double)nds->GetSysClockCycles(0)/33513982.0,samples,samples/secs,lag,el);
 fflush(stdout);
#ifdef PROFILE
 __llvm_profile_write_file();
#endif
 _exit(0); }
