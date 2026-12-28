#pragma once
#include "world.hpp"

// Terraces, decks and cliffs. The traversable top is always aligned with the
// corresponding clearing, irrespective of the irregular silhouette below.
inline void baseTerrain(size_t first=0){
    if(first==0&&region!=3)panel({0,sea,0},X*460,-Z*460,water);
    for(size_t index=first;index<sites.size();++index){
        auto& s=sites[index];
        if(!s.outline.empty()){s.surface=Deck;continue;}
        float r=s.radius;
        V p=s.p;
        if(region==1&&(s.p.y>=13||s.p.x==-45)){
            s.surface=Plank;
            flatPad(p,r+.22,Plank);
            for(int i=0;i<12;i++){
                V a=az(T*i/12)*r;
                beam(p+a-Y*.16,p-Y*2,.24,Timber);
                if(index>=24||!clearAt(p+a,.18))continue;
                lamp(p+a,1.05);
            }
            continue;
        }
        const int floor=(region>=2 && (&s==&sites[0]))?road:ground;
        s.surface=floor;
        flatPad(p,r+.22,floor);
        const int n=32;
        float rot=rnd(0,T);
        for(int j=0;j<n;j++){
            auto edge=[&](int i,int tier){
                float a=i*T/n;
                float w=.4*sinf(a*3+rot)+.2*cosf(a*7-rot);
                float outward=region==3?.9:1.7;
                if(tier==0)return p+az(a)*(r+.16);
                if(tier==1)return p+az(a)*(r+.69+w)-Y*(.27+.29*w);
                if(tier==2)return p+az(a)*(r+outward+1.35*w)-Y*(1.4+w);
                if(region==3)return p+az(a)*(.18*r+1.1*w)-Y*(r*1.25+w);
                float depth=std::max(1.6f,p.y-sea+1);
                return p+az(a)*(r+2.4+std::min(4.f,depth*.12f)+w*2)-Y*depth;
            };
            for(int k=0;k<3;k++)
                ribbon(edge(j,k),edge(j+1,k),edge(j+1,k+1),edge(j,k+1),k==0?ground:rock,rnd(.65,1.07));
            if(region==3){
                triFace(edge(j,3),edge(j+1,3),p-Y*r*1.68,rock);
                if(j%3==0)rod(edge(j,1),edge(j,1)-Y*rnd(1,5),.065,Moss,4,.88,.025);
            }
        }
    }
}
inline void pathTerrain(size_t first=0){
    for(size_t index=first;index<roads.size();++index){
        auto& r=roads[index];
        if(r.kind==Climb){r.surface=Timber;continue;} // Bespoke rung spacing and landings on the same strip.
        auto& pts=r.points;
        const int n=int(pts.size())-1;
        bool bridge=r.kind==Span, wood=bridge||r.kind==Timberway;
        bool raised=wood||r.kind==Arcade||r.kind==Canal;
        r.surface=wood?Plank:r.kind==Stair||r.kind==Arcade?Steps:r.kind==Canal?Tile:road;
        float w=r.width;
        const auto shoulder=[](int i){return 1.14f+.49f*sinf(i*.8f);};
        auto outside=[&](V p){
            return distance2D(p,center(r.from))>sites[r.from].radius+.46&&
                   distance2D(p,center(r.to))>sites[r.to].radius+.46;
        };
        for(int i=0;i<n;i++){
            V a=pts[i],b=pts[i+1],sa=sideOf(pts,i),sb=sideOf(pts,i+1);
            bool exposed=outside((a+b)*.5);
            float breadth=w+.12f;
            int m=exposed?r.surface:road;
            auto band=[&](float k,float l,float y,int mat,float value){
                ribbon(a+sa*k+Y*y,a+sa*l+Y*y,b+sb*l+Y*y,b+sb*k+Y*y,mat,value);
            };
            // Deck board seams and steps, with a flat centre line into the plaza.
            if(exposed&&(wood||r.kind==Stair||r.kind==Arcade)){
                int count=std::max(2,int(ceilf(len(b-a)/.48f)));
                for(int j=0;j<count;j++){
                    float lo=float(j)/count,hi=(j+.957f)/count;
                    V l=mixLinear(a,b,lo),h=mixLinear(a,b,hi);
                    V t=mixLinear(sa,sb,lo)*breadth,u=mixLinear(sa,sb,hi)*breadth;
                    if(!wood)l.y=h.y=std::max(l.y,h.y);
                    ribbon(l-t,l+t,h+u,h-u,m,rnd(.78,1.09));
                    if(!wood){
                        V e=(a.y<b.y?l:h),f=(a.y<b.y?t:u);
                        ribbon(e-f,e+f,e+f-Y*(abs(a.y-b.y)/count+.04),e-f-Y*(abs(a.y-b.y)/count+.04),rock);
                    }
                }
                band(-breadth,breadth,-.034,wood?Bark:rock,.65);
                band(-breadth,breadth,-.19,wood?Bark:rock,.61);
            }else{
                const float tone=rnd(.91,1.02);
                if(exposed){
                    band(-breadth,breadth,.018,m,tone);
                }else{
                    const int arrival=distance2D(a,center(r.from))<distance2D(a,center(r.to))?r.from:r.to;
                    const auto& place=sites[arrival];
                    const bool platform=region==1&&(place.p.y>=13||place.p.x==-45);
                    if(!place.outline.empty()){
                        band(-breadth,breadth,.014,Deck,1);
                        band(-breadth,breadth,-.166,Leather,.73);
                        for(float side:signs){
                            V l=a+sa*breadth*side,h=b+sb*breadth*side;
                            ribbon(l,h,h-Y*.187,l-Y*.187,Timber);
                        }
                    }else if(platform||(region>=2&&arrival==0)){
                        band(-breadth,breadth,.016,platform?Plank:road,1);
                    }else{
                        // At a junction, fade the track into the surface of the clearing.
                        // Use the tone byte for a continuous weight, not brightness.
                        auto corner=[&](V p,V side,float offset){
                            float edge=distance2D(p,place.p)/place.radius;
                            float k=ease(.35f,1.f,edge);
                            k*=1-.54f*offset*offset*(1-ease(.8f,1.f,edge));
                            return point(p+side*(offset*breadth)+Y*.016,Y,Verge,k);
                        };
                        if(std::max(distance2D(a,place.p),distance2D(b,place.p))>place.radius*.32f){
                            for(float s:signs){
                                auto i0=corner(a,sa,0),i1=corner(a,sa,s),i2=corner(b,sb,s),i3=corner(b,sb,0);
                                quad(i0,i1,i2,i3);
                            }
                        }
                    }
                    // A wide road can leave a round landing before its centre
                    // line does. Carry solid banks to the first exposed strip.
                    // Keep suspended walkways and wooden platforms open below.
                    if(place.outline.empty()&&!platform&&!raised){
                        for(float s:signs){
                            V l=a+sa*(s*breadth),h=b+sb*(s*breadth);
                            if(std::max(distance2D(l,place.p),distance2D(h,place.p))<place.radius-.55f)continue;
                            V e=l+sa*(s*shoulder(i))-Y*.34f,f=h+sb*(s*shoulder(i+1))-Y*.34f;
                            ribbon(l+Y*.016f,h+Y*.016f,f,e,ground,.97f);
                            ribbon(e,f,h-Y*1.95f,l-Y*1.95f,rock,.9f);
                        }
                    }
                }
            }
            if(!exposed)continue;
            for(float side:signs){
                V l=a+sa*breadth*side,h=b+sb*breadth*side;
                if(raised){
                    beam(l-Y*.12,h-Y*.12,.22,wood?Timber:rock,Y,.35);
                    ribbon(l,h,h-Y*.24,l-Y*.24,wood?Bark:rock,.84f);
                    if(r.kind==Timberway&&region==1){
                        filament(l+Y*.78,h+Y*.78,.041,Weave);
                        if(i%2==0)rod(l-Y*.142,l+Y*.924,.078,Timber,6);
                        if(i%5==0)lantern(l+Y*1.103,.71);
                    }
                    if(r.kind==Span||r.kind==Arcade){
                        filament(l+Y*.92,h+Y*.92,.058,wood?Timber:Brass);
                        if(i%2==0)rod(l-Y*.21,l+Y*1.1,.09,wood?Timber:Clay,5);
                        if(i%4==0)lantern(l+Y*1.32,1.04);
                    }
                    if(region!=3&&(r.kind==Arcade||r.kind==Timberway)&&i%4==0){
                        rod(l,l-Y*std::max(1.f,l.y-sea),.29,wood?Bark:rock,6);
                    }
                    continue;
                }
                float d0=shoulder(i),d1=shoulder(i+1);
                V e=l+sa*side*d0-Y*.34,f=h+sb*side*d1-Y*.34;
                ribbon(l,h,f,e,ground,rnd(.85,1.07));
                V ea=e+sa*side*1.6,eb=f+sb*side*1.6;
                ea.y=eb.y=sea-1;
                if(region==3){
                    ea=a-Y*5;eb=b-Y*5;
                }
                ribbon(e,f,eb,ea,rock,rnd(.66,1.08));
                if(i%5==0&&r.kind!=Tunnel&&r.kind!=Hollow&&side==(i%2?1:-1))
                    lamp(l+sa*side*.18,1.34);
                if(i%3==0&&region!=2){
                    V p=e+Y*.02;
                    if(region==0)orb(p,{.77,.49,.71},Snow,6);
                    else orb(p,{.69,.5,.8},ground,6);
                }
            }
            if(region==0&&!raised&&r.kind!=Tunnel){
                for(float s:signs){
                    V t=a+sa*w*s,u=b+sb*w*s;
                    filament(t+Y*.48,u+Y*.48,.054,Timber);
                    if(i%2==0)rod(t,t+Y*.75,.079,Bark,5);
                    if(i%6==0)lantern(t+Y*.91,.87);
                }
            }
            if(r.kind==Tunnel||r.kind==Hollow){
                // A full curved passage with a second way out. No closing wall.
                auto at=[&](V p,V v,float t){return p+v*(w+.84)*cosf(t)+Y*(.44+(w+2.85)*sinf(t));};
                int sides=10;
                for(int j=0;j<sides;j++){
                    float u=j*Pi/sides,v=(j+1)*Pi/sides;
                    V l=at(a,sa,u),h=at(a,sa,v),k=at(b,sb,v),o=at(b,sb,u);
                    if(j==0){l.y-=1;o.y-=1;}
                    if(j==sides-1){h.y-=1;k.y-=1;}
                    int mat=r.kind==Hollow?Trunk:region==2?Clay:Cliff;
                    ribbon(l,h,k,o,mat,rnd(.63,1.19));
                    if(region==0&&j>=2&&j<=7&&rnd()<.57)
                        rod(l+Y*.18,l-Y*rnd(.38,1.85),rnd(.11,.4),Ice,5,rnd(.61,1.23),.015);
                }
                if(i%4==0){
                    V p=a+sa*w*(i%8?-1:1);
                    if(region==0)cluster(p,1.69);
                    else lantern(p+Y*1.62,1);
                }
            }
            if(r.kind==Canal){
                for(float s:signs)beam(a+sa*s*w+Y*.12,b+sb*s*w+Y*.12,.38,Clay,Y,.45);
            }
        }
    }
}
inline void journalStands(void (*make)(V,int)=pedestal,float radius=.385f,int original=0){
    markers.clear();
    for(int i=0;i<int(sites.size());i++){
        auto& s=sites[i];
        V best=s.p;
        if(!s.action.empty()){
            // Keep the exact center of every branch point clear. A traveler
            // crossing the clearing should never pass through the journal lamp.
            float score=-999;
            for(int k=0;k<48;k++){
                V q=s.p+az(T*k/48)*2.31;
                float free=2.42f;
                for(auto& w:walls)if(fabsf(w.p.y-q.y)<3)
                    free=std::min(free,distance2D(w.p,q)-w.r);
                for(auto& r:roads){
                    // New branches bend around existing pedestals. Moving a
                    // pedestal could invalidate a player's saved position.
                    if(original&&(r.from>=original||r.to>=original))continue;
                    for(auto v:r.points)if(fabsf(v.y-q.y)<3)
                        free=std::min(free,distance2D(q,v));
                }
                float value=free+.16f*(q.x-s.p.x);
                if(region==1&&i==5&&q.z<s.p.z-1.7f)value+=.92f; // Keep the frog pond open.
                if(value>score){best=q;score=value;}
            }
            make(best,i);
            block(best,radius);
        }
        markers.push_back(best);
    }
}
