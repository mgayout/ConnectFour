#version 450 core
out vec4 FragColor;
uniform vec2 u_resolution;
uniform vec2 u_center;    // position du jeton en espace écran
uniform float u_radius;
uniform vec4 u_color;

void main() {
    vec2 uv = gl_FragCoord.xy / u_resolution;
    vec2 center = u_center / u_resolution;
    float dist = distance(uv, center);
    
    // Bord dentelé (bruit uniquement sur le bord extérieur)
    float r_base = u_radius / u_resolution.x;
    float angle = atan(uv.y - center.y, uv.x - center.x);
    float noise = sin(angle * 30.0) * 0.003;
    float r = r_base + noise;
    
    float alpha = 1.0 - smoothstep(r - 0.002, r, dist);

    // Bord extérieur : ombre progressive
    float shadow = smoothstep(r_base * 0.5, r, dist) * 0.3;

    // Anneau sombre à 70% du rayon (lisse, sans bruit)
    float ringR = r_base * 0.70;
    float ringWidth = 0.006;
    float ring = 1.0 - smoothstep(0.0, ringWidth, abs(dist - ringR));
    float darkRing = ring * 0.25;

    // Centre plus clair (lisse, sans bruit)
    float centerR = r_base * 0.45;
    float centerBright = 1.0 - smoothstep(0.0, centerR, dist);
    float bright = centerBright * 0.15;

    FragColor = vec4(u_color.rgb - shadow - darkRing + bright, alpha);
}