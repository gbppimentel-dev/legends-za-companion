// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Presentation camera: a rectangular window onto the original square map.
// Uniform scale preserves proportions. The wide camera owns its pan/pinch state;
// the compact view continues to use the runtime's original pan_zoom image.
struct MapView {
    float zoom=1,x=0,y=0;
    bool wide=false;
    int Width() const { return wide?1196:za::kMapViewSize; }
    int Height() const { return wide?800:za::kMapViewSize; }
    float Scale() const { return float(Width())/za::kMapTextureSize; }
    int Left() const { return wide?20:za::kMapViewX; }
    int Top() const { return wide?94:za::kMapViewY; }
    float SpanX() const { return Width()/(Scale()*zoom); }
    float SpanY() const { return Height()/(Scale()*zoom); }
    float CenterX() const { return x+SpanX()*.5f; }
    float CenterY() const { return y+SpanY()*.5f; }
    void Clamp() {
        zoom=std::clamp(zoom,1.f,kMapMaxZoom);
        if(wide)zoom=std::round(zoom*1000.f)/1000.f;
        x=std::clamp(x,0.f,std::max(0.f,640.f-SpanX()));
        y=std::clamp(y,0.f,std::max(0.f,640.f-SpanY()));
    }
};
inline MapView MapHome(float zoom,float cx,float cy,bool wide) {
    MapView v{zoom,0,0,wide};v.Clamp();
    v.x=640*cx-v.SpanX()*.5f;v.y=640*cy-v.SpanY()*.5f;v.Clamp();return v;
}
inline MapView MapPan(MapView v,float dx,float dy) {
    v.x-=dx/(v.Scale()*v.zoom);v.y-=dy/(v.Scale()*v.zoom);v.Clamp();return v;
}
inline MapView MapPinch(MapView v,float ratio,float ax,float ay) {
    if(!std::isfinite(ratio)||ratio<=0)return v;
    const float wx=v.x+ax/(v.Scale()*v.zoom),wy=v.y+ay/(v.Scale()*v.zoom);
    v.zoom=std::round(std::clamp(v.zoom*ratio,1.f,kMapMaxZoom)*1000.f)/1000.f;
    v.x=wx-ax/(v.Scale()*v.zoom);v.y=wy-ay/(v.Scale()*v.zoom);v.Clamp();return v;
}
inline MapView ReadMapView(const EdenDsmodHostApi& host,float zoom,float cx,float cy,bool wide) {
    if(wide)return MapHome(zoom,cx,cy,true);
    const auto read=[&](const char* key,float fallback) {
        const auto v=host.get_f64?host.get_f64(host.userdata,key,fallback):fallback;
        return std::isfinite(v)?float(v):fallback;
    };
    const float home_zoom=zoom;
    zoom=std::clamp(read("@view_zoom:lumiose",home_zoom),1.f,kMapMaxZoom);
    MapView shape{zoom,0,0,false};
    const auto pan=[&](const char* key,float center) {
        const float home=(640*center-320/home_zoom)*shape.Scale();
        return std::clamp(read(key,home)/shape.Scale(),0.f,640-640/zoom);
    };
    return {zoom,pan("@view_pan_x:lumiose",cx),pan("@view_pan_y:lumiose",cy),false};
}
