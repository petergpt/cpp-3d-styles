// The eaves opposite Wing Kee. Work in the mirror view on the other side
// of the street, so the return moves across the clocks as the lens travels.
V verandah(V p,V ray,V background){
    float x=p.x-18.f*ray.x/ray.z,y=p.y-18.f*ray.y/ray.z;
    float height=y-.083f*(x+8.41f);
    float bay=fract((x+.536f)/2.158f);
    float pier=ss(.087f,.033f,min(bay,1.f-bay));
    float shadow=ss(.73f,.14f,bay);
    float skyline=ss(2.748f,2.877f,height);
    float cornice=band(height,2.704f,.119f,.038f);
    float soffit=band(height,2.551f,.043f,.035f);
    float rail=band(height,1.789f,.054f,.027f);
    float bars=ss(.26f,.041f,abs(fract((x+.345f)*4.18f)-.5f))*band(height,1.477f,.29f,.075f);
    float slats=band(height,2.073f,.155f,.11f)*band(bay,.656f,.132f,.051f);
    float haze=fb(x*.466f,height*.681f+seconds*.008f);
    V open=V(.556f,.67f,.736f)*(.611f+.414f*haze);
    V wall=mix(V(.059,.087,.093),V(.113,.129,.108),shadow);
    wall=mix(wall,V(.343,.309,.203),slats*.45f);
    wall=mix(wall,V(.452,.379,.224),.76f*pier);
    wall=mix(wall,V(.014,.044,.047),.822f*sat(bars+rail));
    wall=mix(wall,V(.024,.032,.037),.91f*soffit);
    wall=mix(wall,V(.793,.652,.425)*(.73f+.26f*haze),cornice);
    V across=mix(wall,open,skyline);
    float opening=ss(1.13f,1.694f,height)*(.362f+.457f*ss(-1.942f,-.246f,p.x));
    // The regulator case occupies a narrower, oblique pane right of the door.
    return mix(background,across,opening*(p.x>1.f?.371f:.932f));
}
