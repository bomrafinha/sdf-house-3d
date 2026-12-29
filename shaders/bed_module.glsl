precision highp float;

uniform sampler2D u_tex_bed;
uniform int u_useTex_bed;

vec2 mapBed(vec3 p) {
    vec3 hext = vec3(0.9, 0.25, 1.0);
    float d = sdBox(p, hext);
    return vec2(d, 6.0);
}

vec3 shadeBed(float matId, vec3 p, vec3 n) {
    if (u_useTex_bed == 1) {
        vec2 uvTop = vec2((p.x + 0.9) / 1.8, (p.z + 1.0) / 2.0);
        if (n.y > 0.7) {
            return texture(u_tex_bed, clamp(uvTop, 0.0, 1.0)).rgb;
        }
        return triplanarSample(u_tex_bed, p, n, 0.55);
    }
    return vec3(0.88, 0.86, 0.84);
}

vec3 getBedDetailNormal(vec3 p, vec3 n) {
    float bump = 0.02;
    float h = hash21(p.xz * 6.0);
    vec3 t = normalize(vec3(n.z, n.x, -n.y));
    vec3 b = normalize(cross(n, t));
    return normalize(n + (t * (h - 0.5) + b * (h - 0.5)) * bump);
}
