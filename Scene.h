#pragma once
constexpr double tau=6.283185307179586;
struct Scene {
    inline static constexpr const char* names[]={"Ice","Pressure","Ship","Submarine","Bloom"};
    inline static constexpr std::array<double,5> defaults={.73,.54,.56,.52,.65};
    struct Passage {
        double start, duration, direction;
        double run(double t,double random,double gap) {
            if(t>start+duration) {
                start=t+gap*(1.15+.65*random);
                duration=24+9*random;
                direction=-direction;
            }
            return std::clamp((t-start)/duration,0.,1.);
        }
    };
    Passage ship{2,30,1},sub{14,23,-1};
    double stress=0,crack=0,glide=0,side=0,wind=0,water=0,groan=0;
    double prop=0,diesel=0,shaft=0,hull=0,wake=0;
    void step(double t,double fs,const auto& p,double n) {
        stress+=(.18+.63*p[1])*(1+.7*std::sin(t*1.13))/fs;
        if(stress>1) {
            stress=.32*n;
            crack=1;
            side=n;
        }
        crack-=crack*(2.5+2*std::abs(side))/fs;
        glide=std::fmod(glide+tau*(185+1350*crack*crack+75*side)/fs,tau);
        groan=std::fmod(groan+tau*(44+12*std::sin(.56*t)+18*crack)/fs,tau);
    }
    void voice(const auto& v,const auto& p,double t,double n,double& l,double& r) {
        double a=v.phase,b=v.companion;
        double swell=.5+.5*std::sin(.44*t+v.drift*5);
        double bow=.46*std::sin(a+.23*std::sin(b*2))+.32*std::sin(b);
        double glass=.34*std::sin(a*2)+.18*std::sin(3*b+.1)+.09*std::sin(a*5);
        double x=p[0]*v.amp*((.5+.45*swell)*bow+
            (.24+.5*swell+p[1]*crack)*glass+.032*n*crack*p[1]);
        l+=x*(1-v.pan); r+=x*(1+v.pan);
    }
    void environment(const auto& p,double fs,double t,double bass,double n,double m,
                     double& l,double& r,double env) {
        auto put=[&](double x,double pan){l+=env*x*(1-pan); r+=env*x*(1+pan);};
        wind+=(n-wind)*1500/fs;
        water+=(m-water)*320/fs;
        double splinter=crack*(.17*std::sin(glide)+.68*n*std::pow(crack,12));
        put(p[1]*(splinter+.32*water+.12*std::sin(groan)*crack),side*(.4+.55*crack));
        put(p[1]*wind*(.36+.2*std::sin(.71*t)),.54*std::sin(.28*t));
        // A slow diesel fires through the hull. The propeller modulates its wake.
        double u=ship.run(t,n,38), distance=std::sin(tau*.5*u);
        prop+=tau*(1.57-.09*u+.016*std::sin(.91*t))/fs;
        diesel+=tau*(47.5-2.6*u+.26*std::sin(.42*t))/fs;
        double thump=std::pow(.5+.5*std::cos(prop*4),5);
        double motor=(.33+.67*thump)*(.75*std::sin(diesel)+.44*std::sin(2*diesel)+
                    .21*std::sin(3*diesel)+.6*water);
        put(p[2]*distance*motor,ship.direction*(u-.5)*1.44);
        // Under the ice the shaft and low hull modes pass in the opposite direction.
        double z=sub.run(t,m,75), near=std::pow(std::sin(tau*.5*z),2);
        shaft+=tau*(2.18-.13*z)/fs;
        hull+=tau*bass*(1.024-.048*z)/fs;
        wake+=(wind-wake)*590/fs;
        double drone=.64*std::sin(hull)+.19*std::sin(2*hull+.4*std::sin(shaft))
                    +.085*std::sin(6*hull)+wake*(1.9+std::sin(5*shaft));
        put(p[3]*near*drone*(.84+.16*std::cos(5*shaft)),sub.direction*(z-.5)*1.8);
    }
};
