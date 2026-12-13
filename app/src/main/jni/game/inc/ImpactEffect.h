#pragma once
#include <array>
#include <cmath>
#include <algorithm>
#include <imgui/imgui.h>

namespace ImpactEffect {
struct Burst { bool active=false; ImVec2 pos{}; ImVec4 color{1,0.3f,0.2f,1}; float age=0; };
inline std::array<ImVec2,32> previous{};
inline std::array<bool,32> valid{};
inline std::array<Burst,24> bursts{};
inline ptr lastTable=0;

inline ImVec4 ColorFor(int c) {
    if (c == Ball::Classification::CUE_BALL) return ImVec4(0.85f,0.95f,1,1);
    if (c == Ball::Classification::STRIPE) return ImVec4(0.1f,0.65f,1,1);
    if (c == Ball::Classification::EIGHT_BALL) return ImVec4(0.75f,0.15f,1,1);
    return ImVec4(1,0.25f,0.08f,1);
}
inline void Spawn(ImVec2 p, ImVec4 c) {
    int slot=0; float oldest=-1;
    for(int i=0;i<(int)bursts.size();++i){ if(!bursts[i].active){slot=i;break;} if(bursts[i].age>oldest){oldest=bursts[i].age;slot=i;} }
    bursts[slot]={true,p,c,0};
}
inline ImU32 Rgba(ImVec4 c,float a){ return IM_COL32((int)(c.x*255),(int)(c.y*255),(int)(c.z*255),(int)(std::clamp(a,0.0f,1.0f)*255)); }
inline void DrawBurst(ImDrawList* d, Burst& b, float dt) {
    if(!b.active||!d)return; b.age+=dt; const float life=.48f; float t=b.age/life; if(t>=1){b.active=false;return;}
    const int style=persistent_int[O("iImpactStyle")]; if(style==0)return;
    const float f=1-t, p=0.5f+0.5f*sinf(b.age*30); const float r=7+42*t;
    if(style==2 || style==6) for(int n=0;n<3;++n) d->AddCircle(b.pos,r+n*7+p*3,Rgba(b.color,(.75f-n*.18f)*f),32,3.2f*f+1);
    if(style==3){ for(int n=0;n<8;++n){float a=n*.785f+b.age*4; d->AddLine(b.pos+ImVec2(cosf(a)*3,sinf(a)*3),b.pos+ImVec2(cosf(a)*r*1.3f,sinf(a)*r*1.3f),Rgba(b.color,.9f*f),3); } }
    else for(int n=0;n<16;++n){float a=n*.3927f+b.age*5; float rr=r*(.55f+.35f*sinf(n*3+b.age*14)); ImVec2 q=b.pos+ImVec2(cosf(a)*rr,sinf(a)*rr); if(style==5){d->AddLine(b.pos,q,Rgba(ImVec4(.65f,.9f,1,1),.8f*f),2);} else d->AddCircleFilled(q,1.5f+3*f,Rgba(b.color,.9f*f),10);}
    if(style==4) for(int n=0;n<5;++n){float a=b.age*9+n*1.25f; d->AddCircleFilled(b.pos+ImVec2(cosf(a)*r,sinf(a)*r),2+f*2,Rgba(ImVec4(1,1,.75f,1),f),10);}
    d->AddCircleFilled(b.pos,3+5*f,Rgba(ImVec4(1,1,1,1),f),20);
}
inline void Reset(){for(auto&b:bursts)b.active=false; for(auto&v:valid)v=false; lastTable=0;}
inline void Update(Table table, ImDrawList* d){
    if(!table){Reset();return;} ptr now=(ptr)table; if(lastTable && lastTable!=now)Reset(); lastTable=now;
    auto& balls=table.mBalls(); int count=balls?std::min((int)balls.Count,32):0; bool haveHistory=true; std::array<ImVec2,32> current{};
    for(int i=0;i<count;++i){Ball b=balls[i]; if(!b){valid[i]=false;continue;} ImVec2 p=WorldToScreen(b.position()); if(!std::isfinite(p.x)||!std::isfinite(p.y)){valid[i]=false;continue;} if(!valid[i])haveHistory=false; current[i]=p;}
    if(haveHistory){
        for(int i=0;i<count;++i){Ball a=balls[i]; if(!a)continue; for(int j=i+1;j<count;++j){Ball b=balls[j];if(!b)continue;float dx=current[i].x-current[j].x,dy=current[i].y-current[j].y;float dist2=dx*dx+dy*dy;float ra=(float)a.radius(),rb=(float)b.radius();float threshold=(ra+rb)*1.7f;float pdx=previous[i].x-previous[j].x,pdy=previous[i].y-previous[j].y;float prevDist2=pdx*pdx+pdy*pdy; if(dist2<threshold*threshold && prevDist2>=threshold*threshold && valid[i]&&valid[j]) Spawn(ImVec2((current[i].x+current[j].x)*.5f,(current[i].y+current[j].y)*.5f),ColorFor((int)a.classification())); }}
    }
    for(int i=0;i<count;++i){Ball b=balls[i];if(b){previous[i]=current[i];valid[i]=true;}}
    float dt=ImGui::GetIO().DeltaTime>0?ImGui::GetIO().DeltaTime:1.0f/60.0f; for(auto&b:bursts)DrawBurst(d,b,dt);
}
}
