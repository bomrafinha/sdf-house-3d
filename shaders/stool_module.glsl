precision highp float;

uniform sampler2D u_tex_stool;
uniform int u_useTex_stool;
uniform float u_scale_stool;

vec2 mapStool(vec3 p) {
    float hh = 0.225;
    float radius = 0.25;
    float d = sdCylinder(p, radius, hh);
    return vec2(d, 9.0);
}

vec3 shadeStool(float matId, vec3 p, vec3 n) {
    if (u_useTex_stool == 1) {
        if (n.y > 0.7) {
            vec2 uv = (p.xz / 0.5) + 0.5;
            return texture(u_tex_stool, clamp(uv, 0.0, 1.0)).rgb;
        }
        return triplanarSample(u_tex_stool, p, n, max(0.001, u_scale_stool * 2.0));
    }
    return vec3(0.7, 0.5, 0.3);
}

vec3 getStoolDetailNormal(vec3 p, vec3 n) {
    float bump = 0.03;
    float h = hash21(p.xz * 25.0);
    vec3 t = normalize(vec3(n.z, n.x, -n.y));
    vec3 b = normalize(cross(n, t));
    return normalize(n + (t * (h - 0.5) + b * (h - 0.5)) * bump);
}
