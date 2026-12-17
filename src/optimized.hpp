// Optimized exact triangle counting and linear-time k-core peeling.
#pragma once
#include "baselines.hpp"
#include <chrono>
#include <numeric>
#include <random>

struct ForwardGraph { std::vector<std::vector<vid>> out; std::vector<vid> rank; };

inline CoreResult kcore_bucket(const Graph& g) {
    const vid n=g.n(); CoreResult r; r.core.assign(n,0); r.order.reserve(n);
    if (!n) return r;
    std::vector<vid> d(n), bin(g.max_degree()+1), pos(n), vert(n);
    for(vid v=0;v<n;++v) ++bin[g.deg(v)];
    vid start=0;
    for(std::size_t i=0;i<bin.size();++i){ vid num=bin[i]; bin[i]=start; start+=num; }
    for(vid v=0;v<n;++v){ pos[v]=bin[g.deg(v)]++; vert[pos[v]]=v; d[v]=g.deg(v); }
    for(std::size_t i=bin.size();i>1;--i) bin[i-1]=bin[i-2];
    bin[0]=0;
    for(vid i=0;i<n;++i){
        vid v=vert[i]; r.degeneracy=std::max(r.degeneracy,d[v]); r.core[v]=d[v]; r.order.push_back(v);
        for(const vid* p=g.begin(v);p!=g.end(v);++p){ vid u=*p;
            if(d[u]>d[v]){ vid du=d[u], pu=pos[u], pw=bin[du], w=vert[pw];
                if(u!=w){ std::swap(vert[pu],vert[pw]); pos[u]=pw; pos[w]=pu; }
                ++bin[du]; --d[u];
            }
        }
    }
    return r;
}

inline ForwardGraph orient_forward(const Graph& g, const std::string& ordering, std::uint64_t seed=42) {
    vid n=g.n(); std::vector<vid> order(n); std::iota(order.begin(),order.end(),0);
    if(ordering=="random") { std::mt19937_64 rng(seed); std::shuffle(order.begin(),order.end(),rng); }
    else if(ordering=="degasc" || ordering=="degdesc") {
        std::sort(order.begin(),order.end(),[&](vid a,vid b){ if(g.deg(a)!=g.deg(b)) return ordering=="degasc"?g.deg(a)<g.deg(b):g.deg(a)>g.deg(b); return a<b; });
    } else if(ordering=="degeneracy") order=kcore_bucket(g).order;
    ForwardGraph f; f.rank.resize(n); f.out.resize(n);
    for(vid i=0;i<n;++i) f.rank[order[i]]=i;
    for(vid u=0;u<n;++u) for(const vid* p=g.begin(u);p!=g.end(u);++p) if(f.rank[u]<f.rank[*p]) f.out[u].push_back(*p);
    for(auto& a:f.out) std::sort(a.begin(),a.end(),[&](vid x,vid y){return f.rank[x]<f.rank[y];});
    return f;
}

inline std::uint64_t forward_merge(const ForwardGraph& f) {
    std::uint64_t ans=0; const vid n=f.out.size();
    for(vid u=0;u<n;++u) for(std::size_t i=0;i<f.out[u].size();++i){ vid v=f.out[u][i]; const auto& a=f.out[u]; const auto& b=f.out[v]; std::size_t x=i+1,y=0;
        while(x<a.size()&&y<b.size()){ if(f.rank[a[x]]<f.rank[b[y]]) ++x; else if(f.rank[b[y]]<f.rank[a[x]]) ++y; else {++ans;++x;++y;} }
    } return ans;
}
inline std::uint64_t forward_gallop(const ForwardGraph& f) {
    std::uint64_t ans=0; const vid n=f.out.size();
    for(vid u=0;u<n;++u) for(std::size_t i=0;i<f.out[u].size();++i){ vid v=f.out[u][i]; const auto& a=f.out[u]; const auto& b=f.out[v];
        for(std::size_t j=i+1;j<a.size();++j) ans += std::binary_search(b.begin(),b.end(),a[j],[&](vid x,vid y){return f.rank[x]<f.rank[y];});
    } return ans;
}
inline std::uint64_t forward_bitmap(const ForwardGraph& f) {
    std::uint64_t ans=0; const vid n=f.out.size(); std::vector<unsigned char> mark(n,0);
    for(vid u=0;u<n;++u){ for(vid w:f.out[u]) mark[w]=1;
        for(std::size_t i=0;i<f.out[u].size();++i){ vid v=f.out[u][i]; for(vid w:f.out[v]) if(f.rank[w]>f.rank[v]&&mark[w]) ++ans; }
        for(vid w:f.out[u]) mark[w]=0;
    } return ans;
}
inline std::uint64_t forward_hybrid(const ForwardGraph& f, vid threshold=128) {
    std::uint64_t ans=0; const vid n=f.out.size(); std::vector<unsigned char> mark(n,0);
    for(vid u=0;u<n;++u){ const auto& a=f.out[u];
        if(a.size()>=threshold){ for(vid w:a)mark[w]=1; for(std::size_t i=0;i<a.size();++i){vid v=a[i];for(vid w:f.out[v])if(f.rank[w]>f.rank[v]&&mark[w])++ans;} for(vid w:a)mark[w]=0; }
        else for(std::size_t i=0;i<a.size();++i){vid v=a[i];const auto& b=f.out[v];for(std::size_t j=i+1;j<a.size();++j)ans+=std::binary_search(b.begin(),b.end(),a[j],[&](vid x,vid y){return f.rank[x]<f.rank[y];});}
    } return ans;
}
