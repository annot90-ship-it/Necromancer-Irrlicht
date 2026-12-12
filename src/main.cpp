#include <irrlicht.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace irr;
namespace {
constexpr f32 PI=3.14159265358979323846f;
constexpr int SKELETON_COUNT=18, ORC_GROUPS=18, ORCS_PER_GROUP=5, ORC_COUNT=90;
constexpr f32 ORC_RING_RADIUS=30.0f;
constexpr u32 RESPAWN_MS=20000;
struct InputReceiver final: IEventReceiver {
 bool keys[KEY_KEY_CODES_COUNT]{}; s32 mouseX=0,mouseY=0; bool mouseMoved=false;
 bool OnEvent(const SEvent& e) override {
  if(e.EventType==EET_KEY_INPUT_EVENT){keys[e.KeyInput.Key]=e.KeyInput.PressedDown;return true;}
  if(e.EventType==EET_MOUSE_INPUT_EVENT&&e.MouseInput.Event==EMIE_MOUSE_MOVED){mouseX=e.MouseInput.X;mouseY=e.MouseInput.Y;mouseMoved=true;return true;}
  return false;
 }
 bool down(EKEY_CODE k)const{return keys[k];}
};
struct Fighter {
 scene::ISceneNode *body=nullptr,*head=nullptr,*weapon=nullptr;
 core::vector3df pos,spawn; f32 yaw=0,hp=100,attackClock=0;
 u32 respawnAt=0; bool skeleton=false,alive=true;
};
void setColor(scene::ISceneNode*n,const video::SColor&c){if(!n)return;n->setMaterialFlag(video::EMF_LIGHTING,false);n->setMaterialFlag(video::EMF_BACK_FACE_CULLING,false);n->getMaterial(0).DiffuseColor=c;n->getMaterial(0).AmbientColor=c;}
Fighter makeFighter(scene::ISceneManager*smgr,const core::vector3df&p,bool skeleton,f32 scale=1.0f){
 Fighter f;f.pos=f.spawn=p;f.skeleton=skeleton;f.hp=skeleton?125.0f:85.0f;
 f.body=smgr->addCubeSceneNode(1,nullptr,-1,p,core::vector3df(),core::vector3df(.72f*scale,1.45f*scale,.48f*scale));
 f.head=smgr->addCubeSceneNode(1,nullptr,-1,p+core::vector3df(0,.95f*scale,0),core::vector3df(),core::vector3df(.48f*scale,.48f*scale,.48f*scale));
 f.weapon=smgr->addCubeSceneNode(1,nullptr,-1,p+core::vector3df(.48f*scale,.1f*scale,0),core::vector3df(0,0,-18),core::vector3df(.16f*scale,1.05f*scale,.16f*scale));
 setColor(f.body,skeleton?video::SColor(255,205,205,185):video::SColor(255,105,70,50));
 setColor(f.head,skeleton?video::SColor(255,225,220,195):video::SColor(255,135,92,58));
 setColor(f.weapon,skeleton?video::SColor(255,125,125,135):video::SColor(255,90,65,45));return f;
}
void placeFighter(Fighter&f){
 if(!f.alive){if(f.body)f.body->setVisible(false);if(f.head)f.head->setVisible(false);if(f.weapon)f.weapon->setVisible(false);return;}
 const core::vector3df forward(std::sin(f.yaw),0,std::cos(f.yaw)),side(std::cos(f.yaw),0,-std::sin(f.yaw));
 f.body->setVisible(true);f.body->setPosition(f.pos+core::vector3df(0,.78f,0));f.body->setRotation(core::vector3df(0,f.yaw*180/PI,0));
 f.head->setVisible(true);f.head->setPosition(f.pos+core::vector3df(0,1.72f,0));
 f.weapon->setVisible(true);f.weapon->setPosition(f.pos+side*.48f+forward*.18f+core::vector3df(0,.72f,0));f.weapon->setRotation(core::vector3df(0,f.yaw*180/PI,-18));
}
f32 distanceXZ(const core::vector3df&a,const core::vector3df&b){f32 x=a.X-b.X,z=a.Z-b.Z;return std::sqrt(x*x+z*z);}
int nearestAlive(const std::vector<Fighter>&v,const core::vector3df&p){int best=-1;f32 bestD=1e9f;for(int i=0;i<(int)v.size();++i)if(v[i].alive){f32 d=distanceXZ(v[i].pos,p);if(d<bestD){bestD=d;best=i;}}return best;}
}
int main(){
 InputReceiver receiver;SIrrlichtCreationParameters params;params.DriverType=video::EDT_DIRECT3D9;params.WindowSize=core::dimension2du(1280,720);params.Bits=32;params.ZBufferBits=16;params.Fullscreen=false;params.Stencilbuffer=false;params.Vsync=false;params.AntiAlias=0;params.EventReceiver=&receiver;
 IrrlichtDevice*device=createDeviceEx(params);if(!device){std::fprintf(stderr,"Could not create Direct3D 9 device.\n");return 1;}
 device->setWindowCaption(L"Necromancer - 18 Skeletons vs 90 Orcs");device->getCursorControl()->setVisible(false);
 video::IVideoDriver*driver=device->getVideoDriver();scene::ISceneManager*smgr=device->getSceneManager();
 auto*ground=smgr->addCubeSceneNode(1,nullptr,-1,core::vector3df(0,-.65f,0),core::vector3df(),core::vector3df(100,1.3f,100));setColor(ground,video::SColor(255,62,75,59));
 // Temporary low-poly stand-ins keep the stress test self-contained; source GLTF/GLB/FBX conversion is a separate import step.
 Fighter player=makeFighter(smgr,core::vector3df(0,0,0),true,1.18f);setColor(player.body,video::SColor(255,48,42,70));setColor(player.head,video::SColor(255,90,70,110));setColor(player.weapon,video::SColor(255,150,110,190));
 std::vector<Fighter>skeletons;skeletons.reserve(SKELETON_COUNT);
 for(int i=0;i<SKELETON_COUNT;++i){f32 a=2*PI*i/SKELETON_COUNT,r=3.2f+(i%3)*.7f;skeletons.push_back(makeFighter(smgr,core::vector3df(std::cos(a)*r,0,std::sin(a)*r),true,.88f));}
 std::vector<Fighter>orcs;orcs.reserve(ORC_COUNT);
 for(int g=0;g<ORC_GROUPS;++g){f32 a=2*PI*g/ORC_GROUPS;core::vector3df center(std::cos(a)*ORC_RING_RADIUS,0,std::sin(a)*ORC_RING_RADIUS),tangent(-std::sin(a),0,std::cos(a));
  for(int j=0;j<ORCS_PER_GROUP;++j){f32 offset=(j-2)*1.35f;core::vector3df p=center+tangent*offset+core::vector3df(0,0,(j%2)? .7f:-.7f);orcs.push_back(makeFighter(smgr,p,false,.95f));}}
 auto*camera=smgr->addCameraSceneNode();f32 yaw=0,pitch=.28f;const s32 cx=640,cy=360;device->getCursorControl()->setPosition(cx,cy);camera->setFarValue(180);
 u32 previous=device->getTimer()->getTime(),lastCaption=previous;f32 aiAccumulator=0;
 while(device->run()){
  u32 now=device->getTimer()->getTime();f32 dt=std::min(.05f,(now-previous)/1000.0f);previous=now;
  if(!device->isWindowActive()){device->yield();continue;}if(receiver.down(KEY_ESCAPE))break;
  if(receiver.mouseMoved){yaw+=(receiver.mouseX-cx)*.0025f;pitch+=(receiver.mouseY-cy)*.002f;pitch=core::clamp(pitch,-.05f,.85f);receiver.mouseMoved=false;device->getCursorControl()->setPosition(cx,cy);}
  f32 fx=std::sin(yaw),fz=std::cos(yaw),rx=std::cos(yaw),rz=-std::sin(yaw),mx=0,mz=0;
  if(receiver.down(KEY_KEY_W)){mx+=fx;mz+=fz;}if(receiver.down(KEY_KEY_S)){mx-=fx;mz-=fz;}if(receiver.down(KEY_KEY_D)){mx+=rx;mz+=rz;}if(receiver.down(KEY_KEY_A)){mx-=rx;mz-=rz;}
  f32 ml=std::sqrt(mx*mx+mz*mz);if(ml>.001f){player.pos.X+=mx/ml*7*dt;player.pos.Z+=mz/ml*7*dt;player.yaw=std::atan2(mx,mz);}placeFighter(player);
  f32 cp=std::cos(pitch),sp=std::sin(pitch);core::vector3df look(std::sin(yaw)*cp,sp,std::cos(yaw)*cp);camera->setPosition(player.pos-look*9+core::vector3df(0,3.3f,0));camera->setTarget(player.pos+core::vector3df(0,1.15f,0));camera->setUpVector(core::vector3df(0,1,0));
  aiAccumulator+=dt;if(aiAccumulator>=.10f){f32 step=aiAccumulator;aiAccumulator=0;
   for(auto&s:skeletons){if(!s.alive){if(now>=s.respawnAt){s.alive=true;s.hp=125;s.pos=s.spawn;s.attackClock=0;}placeFighter(s);continue;}
    int ti=nearestAlive(orcs,s.pos);if(ti>=0){Fighter&o=orcs[ti];f32 d=distanceXZ(s.pos,o.pos);s.yaw=std::atan2(o.pos.X-s.pos.X,o.pos.Z-s.pos.Z);
     if(d>1.55f){f32 vx=(o.pos.X-s.pos.X)/std::max(d,.001f),vz=(o.pos.Z-s.pos.Z)/std::max(d,.001f);s.pos.X+=vx*4.2f*step;s.pos.Z+=vz*4.2f*step;}
     else{s.attackClock+=step;if(s.attackClock>=.85f){o.hp-=13;s.attackClock=0;if(o.hp<=0){o.alive=false;o.respawnAt=now+RESPAWN_MS;placeFighter(o);}}}}
    placeFighter(s);}
   for(auto&o:orcs){if(!o.alive){if(now>=o.respawnAt){o.alive=true;o.hp=85;o.pos=o.spawn;o.attackClock=0;}placeFighter(o);continue;}
    int ti=nearestAlive(skeletons,o.pos);if(ti>=0){Fighter&s=skeletons[ti];f32 d=distanceXZ(o.pos,s.pos);o.yaw=std::atan2(s.pos.X-o.pos.X,s.pos.Z-o.pos.Z);
     if(d>1.65f){f32 vx=(s.pos.X-o.pos.X)/std::max(d,.001f),vz=(s.pos.Z-o.pos.Z)/std::max(d,.001f);o.pos.X+=vx*2.65f*step;o.pos.Z+=vz*2.65f*step;}
     else{o.attackClock+=step;if(o.attackClock>=1.25f){s.hp-=7;o.attackClock=0;if(s.hp<=0){s.alive=false;s.respawnAt=now+RESPAWN_MS;placeFighter(s);}}}}
    placeFighter(o);}
  }
  driver->beginScene(true,true,video::SColor(255,91,119,145));smgr->drawAll();driver->endScene();
  if(now-lastCaption>=500){int as=0,ao=0;for(const auto&s:skeletons)if(s.alive)++as;for(const auto&o:orcs)if(o.alive)++ao;
   core::stringw cap=L"Necromancer | FPS: ";cap+=driver->getFPS();cap+=L" | Skeletons: ";cap+=as;cap+=L"/18 | Orcs: ";cap+=ao;cap+=L"/90 | Groups: 18x5 | Ring: 30m | Drawn: ";cap+=static_cast<s32>(driver->getPrimitiveCountDrawn());device->setWindowCaption(cap.c_str());lastCaption=now;}
 }
 device->drop();return 0;
}
