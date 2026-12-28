#pragma once
#include "world.hpp"

// Four freely observable creatures. The origin, dimensions and local bones
// are authored here. A single pose is used by both renderers and the mirrors.
namespace sightings {
enum Bone { Core=184, Head, Right, Left, HindRight, HindLeft, Tail, Crest };
inline int siteId;
inline V root,excursion,shot;
inline float scale,heading,period;

inline void place(){
    if(region==0){
        siteId=12;root=center(12)+V{.29,5.67,11.82};
        excursion=O;scale=1.86;heading=-2.24;period=12;shot={Pi+.071f,-.04,10.73};
        // This snowy ledge is supported from below, beyond the fork in the path.
        crag(root-Y*13,4.94,12.86,Cliff,.76,19,.14,.79);
        orb(root-Y*.532,{4.19,.553,3.32},Snow,24);
        // A broken overhang catches ice and separates the shelf from the valley.
        for(int j=0;j<26;j++){
            const float a=T*j/26.f;
            V q=root+V{3.57f*sinf(a),-.383f,2.91f*cosf(a)};
            const float len=.61f+noise2(j,3.4f)*1.62f;
            rod(q,q-Y*len,.149f+(j%3)*.063f,j%5==0?Crystal:Ice,6,.82,.006f);
            orb(q,{.396f,.205f,.37f},Snow,9);
        }
        for(int j=0;j<13;j++){
            V p=root+az(T*j/13)*(j%2?3.28:3.61)-Y*.55;
            orb(p,{.93,.423,.92},j%3==0?Stone:Snow,9);
            if(j%3==0)cluster(p-Y*.29,.63);
        }
    }else if(region==1){
        siteId=16;root=center(16)+V{3.42,6.17,-2.87};
        excursion={1.16,.45,.79};scale=1.14;heading=-.73;period=10.82;shot={.79,.067,10.43};
    }else if(region==2){
        siteId=18;root=center(18)+V{0,12.05,-6.078};
        excursion={1.39,.67,1.37};scale=1.6;heading=.23;period=13.65;shot={.217,-.117,16.02};
    }else{
        siteId=16;root=center(16)+V{0,23.72,-38.51};
        excursion={32.6,2.07,12.62};scale=2.36;heading=1.58;period=56.8;shot={-.181,.116,27.13};
    }
}
inline void exportSight(std::ostream& stream){
    stream<<"{\"site\":"<<siteId<<",\"root\":["<<root.x<<','<<root.y<<','<<root.z
          <<"],\"orbit\":["<<excursion.x<<','<<excursion.y<<','<<excursion.z
          <<"],\"scale\":"<<scale<<",\"yaw\":"<<heading<<",\"period\":"<<period
          <<",\"camera\":["<<shot.x<<','<<shot.y<<','<<shot.z<<"]}";
}

inline void horn(V a,V b,V c,V d,float thickness,float tip=0){
    cord(a,b,c,d,thickness,Honey,14,7,1.08,tip+.007f);
    if(tip==0)ball(d,.029,Wick,8);
}
inline void deer(){
    // Tapered rib cage, tucked abdomen, hindquarters and brisket.
    patch(24,34,[](float u,float v){
        float t=u*T,z=(v-.5f)*2.065f;
        float body=powf(std::max(.0001f,sinf(Pi*v)),.448f);
        float shoulder=bell((z-.527f)*3.4),haunch=bell((z+.667f)*3.9);
        float w=.33f+.08f*haunch+.074f*shoulder;
        float d=.44f-.072f*bell((z+.21f)*4.32f)+.134f*shoulder+.089f*haunch;
        return V{sinf(t)*w*body,1.37f+cosf(t)*d*body+.083f*haunch,z};
    },Pearl,1,1,true);
    // The forelimbs have a rear-pointing elbow. The back legs use a high hock.
    for(float s:signs){
        V shoulder={s*.208f,1.55f,.57f},elbow={s*.214f,.987f,.498f+s*.085f};
        V wrist={s*.227f,.52f,.635f+s*.159f},fetlock={s*.242f,.188f,.594f+s*.195f};
        V hip={s*.226f,1.47f,-.625f},stifle={s*.20f,.942f,-.44f+s*.084f};
        V hock={s*.226f,.579f,-.834f+s*.142f},back={s*.214f,.181f,-.719f+s*.249f};
        egg(shoulder+Y*.165,elbow-Y*.15,.139,.193,Pearl,18,1.08);
        egg(hip+Y*.299,stifle-Y*.158,.184,.266,Pearl,20);
        for(int leg:{0,1}){
            V knee=leg?stifle:elbow,joint=leg?hock:wrist,foot=leg?back:fetlock;
            rod(knee,joint,leg?.13:.099,Pearl,11,1,.059);
            ball(joint,.066,Pearl,10);
            rod(joint,foot,.052,Pearl,10,.885,.037);
            ball(foot,.056,Pearl,10);
            rod(foot,foot-Y*.072+Z*.029,.045,Honey,10,1,.057);
            orb(foot-Y*.113+Z*.047,{.073,.066,.112},Velvet,12);
            disc(foot+Y*.109,Y,.051,.032,Honey,12);
        }
        for(int j=0;j<12;j++){
            float z=-.722f+j*.099f;
            float y=1.54f+.071f*sinf(j*1.21f);
            float x=.304f+.012f*cosf(j*1.75f);
            ball({s*x,y,z},.017f+.016f*sinf(Pi*j/12),Wick,8);
        }
    }
    {
        Scope tail({},Tail);
        egg({0,1.567,-.91},{0,1.69,-1.295},.093,.106,Pearl,14);
        cord({0,1.62,-1.21},{0,1.68,-1.292},{0,1.67,-1.373},{0,1.521,-1.48},.083,Pearl,8,5,1,.009);
    }
    strand(18,16,[](float t){
        return cubic({0,1.33,.475},{0,1.71,.91},{0,2.19,.859},{0,2.35,1.08},t);
    },[](float u){return mixLinear(.371,.165,u);},Pearl);
    for(int i=0;i<12;i++){
        float t=i/12.f;
        V root={0,1.555f+t*.71f,.441f+.332f*t};
        cord(root,root+Y*.075-Z*.142,root-Z*.33,root-Z*.336-Y*.187,.056,Pearl,8,5,.91,.004);
    }
    torus({0,1.962,.899},norm(Y+Z*.31),.246,.029,Honey,26);
    ball({0,1.779,1.12},.072,Glow,12);
    Scope head({},Head);
    orb({0,2.364,1.108},{.188,.212,.276},Pearl,22);
    egg({0,2.427,1.14},{0,2.138,1.588},.129,.121,Pearl,20);
    orb({0,2.225,1.488},{.116,.080,.086},Velvet,14);
    cord({0,2.265,1.136},{0,2.188,1.25},{0,2.164,1.39},{0,2.163,1.447},.082,Pearl,10,6,.91,.046);
    for(float s:signs){
        orb({s*.146f,2.399,1.265},{.035,.041,.051},Velvet,12);
        ball({s*.172f,2.412,1.278},.014,Light,9);
        V ear={s*.147f,2.458,.985},tip={s*.463f,2.657,.814};
        egg(ear,tip,.068,.091,Pearl,16);
        egg(ear+Z*.041,tip+Z*.024-Y*.022,.042,.046,Petal,14,.88);
        V a={s*.079f,2.489,1.095},b={s*.375f,2.876,.728},c={s*.729f,3.163,.428};
        horn(a,a+Y*.32,b+Z*.15,b,.056,.039);
        horn(b,b+X*s*.17,c-Y*.126,c,.042,.018);
        horn(c,c+Y*.153,c+Y*.255+Z*.042,c+Y*.428+X*s*.116,.022);
        horn({s*.136f,2.697,1.038},{s*.209f,2.764,1.137},{s*.22f,2.912,1.276},{s*.213f,3.023,1.309},.035);
        horn(b,b+Y*.131,b+Y*.31+Z*.11,b+Y*.441+Z*.174,.032);
        horn(c,c-X*s*.025+Z*.057,c+Y*.15+Z*.266,c+Y*.25+Z*.302,.023);
        horn(b+X*s*.206+Y*.131-Z*.18,b+X*s*.194+Y*.297,b+X*s*.272+Y*.364,b+X*s*.27+Y*.51-Z*.15,.027);
    }
}

// A luna moth with four independently folded membranes. Every patch, vein and
// eyespot is evaluated on the same curved surface so its color follows a fold.
inline void moth(){
    egg({0,-1.361,0},{0,.634,0},.155,.159,Velvet,18);
    orb({0,.227,0},{.27,.551,.245},Pearl,18);
    for(int j=0;j<9;j++)torus(Y*(-.23f-j*.111f),Y,.141f-j*.006f,.028,j%3==1?Glow:Honey,16,5);
    ball(Y*.656,.228,Velvet,17);
    for(float s:signs){
        ball({s*.136f,.676,.125},.112,Honey,14);
        ball({s*.167f,.708,.213},.031,Wick,10);
        auto antenna=[&](float t){return cubic({s*.13f,.726f,.073f},{s*.374f,1.26f,.26f},
                                                  {s*.868f,1.36f,.31f},{s*1.15f,1.21f,.337f},t);};
        strand(14,6,antenna,[](float t){return .021f*(1-.78f*t);},Honey);
        for(int k=1;k<14;k++){
            float a=k/15.f;
            V p=antenna(a);
            rod(p,p+V{.079f*s,.167f*sinf(a*Pi),.012},.014,Honey,4,1,.004);
        }
        for(int back=0;back<2;back++){
            Scope wing({},back?(s>0?HindRight:HindLeft):(s>0?Right:Left));
            const V start=back?V{s*.11f,-.078,0}:V{s*.09f,.261,.032};
            auto web=[&](float t,float r){
                V end;
                if(back)end=cubic({.89f,.317f,0},{3.91f,-.021f,.024f},
                                  {2.97f,-2.62f,-.24f},{.225f,-1.167f,-.162f},t);
                else if(t<.43f)end=cubic({.51f,.892f,0},{1.56f,2.214f,-.217f},
                                           {2.773f,2.351f,.036f},{3.761f,2.106f,-.176f},t/.43f);
                else end=cubic({3.761f,2.106f,-.176f},{3.225f,.51f,0},
                               {3.569f,-.729f,-.237f},{.24f,-.131f,0},(t-.43f)/.57f);
                end.x*=s;
                V p=mixLinear(start,end,r);
                p.z+=.168f*sinf(r*Pi)+.047f*cosf(51*t)*r*r+(back?-.122f:.023f);
                return p;
            };
            const int count=back?11:14;
            for(int seg=0;seg<count;seg++){
                auto portion=[&](float a,float b,int m,float v){
                    patch(6,6,[&](float u,float f){return web((u+seg)/count,mixLinear(a,b,f));},m,v);
                };
                portion(0,.22,Velvet,.93);
                portion(.22,.286,Honey,.91);
                portion(.286,.75,seg%3?SeaGlass:TealSilk,.93f+.066f*(seg%3));
                portion(.75,.84,TealSilk,1.13);
                portion(.84,.871,Glow,.76);
                portion(.871,.98,Velvet,.88);
                portion(.98,1,Honey,1.24);
                strand(12,4,[&](float r){return web(seg/float(count),r)+Z*.012;},[](float t){return .016f-t*.009f;},Velvet);
                V speck=web((seg+.53f)/count,.925)+Z*.016;
                ball(speck,seg%2?.035:.042,Wick,8);
            }
            V eye=web(back?.52f:.54f,.581f)+Z*.047;
            for(int j=0;j<4;j++){
                float r=(back?.226f:.293f)*(1-j*.229f);
                disc(eye+Z*(.009*j),Z,r,.013,j==0?Velvet:j==1?Honey:j==2?Velvet:Wick,24);
            }
            if(back){
                V q=web(.642,1);
                cord(q,q+X*s*.22-Y*1.1,q-X*s*.75-Y*1.39,q-X*s*.05-Y*2.36,.087,SeaGlass,26,7,1.13,.019);
                ball(q-X*s*.05-Y*2.36,.049,Glow,8);
            }
        }
    }
}

inline void plume(V a,V b,V side,float w,int m,float lift,float shade=1){
    auto locus=[&](float t){return mixLinear(a,b,t)+Y*(lift*sinf(Pi*t));};
    auto feather=[&](float u,float t){
        float width=powf(std::max(.00001f,sinf(Pi*t)),.61f)*w;
        return locus(t)+side*((2*u-1)*width)+Y*(.052f*(1-std::abs(2*u-1)));
    };
    patch(5,12,feather,m,shade);
    strand(12,4,[&](float t){return locus(t)+Y*.042;},[&](float t){return w*.084f*(1.1f-t);},Honey,.92);
}
inline void sunbird(){
    egg({0,-.07,-1.64},{0,.14,1.16},.38,.391,Ember,24);
    egg({0,-.27,-.37},{0,.001,1.092},.331,.236,Honey,20);
    {
        Scope neck({},Head);
        cord({0,.068,.53},{0,.062,.934},{0,.477,1.011},{0,.554,1.314},.327,Ember,17,12,1,.196);
        orb({0,.598,1.379},{.247,.238,.361},Honey,18);
        cord({0,.575,1.573},{0,.58,1.832},{0,.581,1.918},{0,.437,2.163},.11,Honey,13,9,.78,.014);
        for(float s:signs){
            egg({.226f*s,.622,1.316},{.165f*s,.629,1.636},.069,.049,Velvet,11);
            ball({.214f*s,.632,1.499},.039,Wick,8);
            for(int j=0;j<4;j++){
                V root={s*(.044f+j*.031f),.746,1.232f};
                V end=root+Y*(.35f+j*.112f)-Z*(1.33f-j*.097f)+X*s*j*.082;
                cord(root,root+Y*.106,end+Y*.017+Z*.47,end,.031,j%2?Honey:Ember,13,6,1,.002);
            }
        }
    }
    for(float s:signs){
        {
            Scope fan({},Tail);
            for(int j=0;j<7;j++){
                const float f=j/6.f;
                V root={s*.124f,-.017,-1.017};
                V end={s*(.131f+1.16f*f),-.65f+.49f*f,-5.203f+2.08f*f};
                plume(root,end,X,.255f,j%3?Ember:Honey,.38f,.82f+.24f*f);
                V bead=mixLinear(root,end,.8);
                ball(bead+Y*.20,.055,Light,8);
            }
        }
        {
            Scope feather({},s>0?Right:Left);
            // Leading edge crests above the shoulder, then descends into a
            // fan of separate primaries with a narrower tip on each vane.
            auto edge=[&](float t){return cubic({s*.161f,.202,.653},{s*1.63f,.334f,.85f},
                                                 {s*2.71f,.49f,.74f},{s*4.16f,.168f,-.36f},t);};
            strand(24,9,edge,[](float u){return .144f*(1-.91f*u);},Honey);
            patch(30,7,[&](float u,float v){
                return edge(u)-Z*(v*(1.46f-.61f*u))+Y*(sinf(v*Pi)*.094f-.11f*v);
            },Ember);
            for(int j=0;j<18;j++){
                float u=(j+.33f)/18.f;
                V a=edge(u);
                V end=a+X*s*(.13f+1.11f*u)-Y*(.39f+.143f*u)-Z*(2.584f-.58f*u-.441f*u*u);
                plume(a,end,norm(X*s+Z*(.21f+.5f*u)),.258f-u*.068f,j%4?Ember:Honey,.026f,.97f+.119f*cosf(j*1.21f));
                V q=a+X*s*.49*u-Z*(1.29f-.336f*u)+Y*.018;
                plume(a+Y*.058,q,X*s,.202f,j%3?Honey:Ember,.054f,.95f+.063f*sinf(j));
                ball(a+Y*.135-Z*.17,j%2?.038:.048,Wick,7);
            }
        }
    }
}

inline void whale(){
    // Sixteen metres before scaling. A single smooth peduncle runs all the
    // way to the horizontal flukes. The throat pleats share the body profile.
    auto girth=[](float z){
        float shoulder=1.682f*bell((z-1.84f)/5.12f)+.185f;
        return shoulder*std::sqrt(std::max(.00001f,1.f-sq(std::max(0.f,(z-4.47f)/2.18f))));
    };
    auto spine=[](float z){return .079f+.458f*bell((z+6.61f)/2.99f)+.164f*bell((z-5.05f)/1.95f);};
    auto skin=[&](float a,float z,float f=1.f){
        float g=girth(z)*f;
        float round=.818f+.117f*bell((z-4.14f)/2.53f);
        return V{round*g*sinf(a),spine(z)+g*cosf(a),z};
    };
    for(float s:signs){
        const float border=1.84f;
        patch(19,63,[&](float u,float v){return skin(s*u*border,-7.66f+14.31f*v);},Midnight,1);
        patch(17,63,[&](float u,float v){return skin(s*mixLinear(border,Pi,u),-7.66f+14.31f*v);},Pearl,.89);
        for(int j=0;j<13;j++){
            float a=border+.089f*j;
            strand(29,4,[&](float t){return skin(s*(a+.114f*(1-t)),mixLinear(-2.68f+.105f*j,6.548f,t),1.007);},
                   [](float t){return .011f+.026f*sinf(t*Pi);},TealSilk,.771);
        }
        strand(30,5,[&](float t){return skin(s*(1.849f-.061f*sinf(Pi*t)),mixLinear(2.438f,6.627f,t),1.011);},
               [](float t){return .032f+.019f*sinf(Pi*t);},Velvet);
        V eye=skin(s*1.56f,3.38,1.004);
        orb(eye,{.063,.13,.206},Velvet,14);
        ball(eye+X*s*.051+Z*.046,.051,Glow,10);
        V previous;
        for(int j=0;j<73;j++){
            float t=j/73.f,z=mixLinear(-6.f,5.94f,t);
            float angle=s*(1.19f+.21f*sinf(19*t)+.079f*sinf(71*t));
            V p=skin(angle,z,1.013);
            if(j>0)rod(previous,p,.009,Honey,4);
            previous=p;
            if(j%6==0)ball(p,.069,Glow,8);
            else if(j%2==1)ball(p,.031,Wick,7);
            ball(skin(s*(.48f+.298f*sinf(j*1.63f)),z,1.012),j%4?.025:.045,SeaGlass,6);
        }
        {
            Scope fin({},s>0?Right:Left);
            auto blade=[&](float u,float t){
                float chord=1.17f*powf(std::max(.0004f,sinf(Pi*t)),.72f);
                V p=cubic({s*.976f,-.718,2.313},{s*2.245f,-1.737,1.966},
                          {s*3.883f,-2.122,-1.22},{s*5.17f,-1.76,-2.26},t);
                float edge=sinf(t*Pi*16)*.033f;
                return p+Z*((u-.54f)*chord+edge)+Y*(.314f*u*u-.089f)*chord;
            };
            patch(12,32,blade,TealSilk);
            strand(32,5,[&](float t){return blade(.93,t);},
                   [](float t){return .084f*powf(std::max(.0002f,sinf(Pi*t)),.62f);},Pearl);
            for(int j=0;j<12;j++)ball(blade(.66f,(j+.37f)/12),.041,Glow,7);
        }
        {
            Scope fins({},Tail);
            auto fluke=[&](float u,float t){
                V p=cubic({.021,.49,-7.26},{1.32,.55,-7.07},{2.458,.36,-7.67},{3.147,.864,-8.85},t);
                p.x*=s;
                float chord=(1-t)*(.822f+.94f*sinf(t*Pi));
                return p-Z*((u-.61f)*chord)+Y*(sinf(u*Pi)*.193f*chord);
            };
            patch(14,24,fluke,Midnight);
            strand(28,5,[&](float t){return fluke(1,t);},[](float){return .029f;},SeaGlass);
            for(int j=1;j<14;j++)ball(fluke(.82f,j/14.f),.032,Wick,7);
        }
    }
    cord({0,.63,-3.89},{0,1.51,-4.2},{0,1.37,-4.72},{0,1.74,-5.22},.336,Midnight,18,9,1,.028);
}
inline void model(){
    Scope pose({},Core);
    if(region==0)deer();else if(region==1)moth();else if(region==2)sunbird();else whale();
}
}
