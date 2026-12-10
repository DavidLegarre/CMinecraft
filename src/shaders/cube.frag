#version 460 core

in vec3 v_normal;
out vec4 frag_color;

void main() {
    vec3 light_dir = normalize(vec3(0.4, 0.9, 0.3));
    vec3 base_color = vec3(0.45, 0.65, 0.30);

    float diffuse = max(dot(normalize(v_normal), light_dir), 0.0);
    frag_color = vec4(base_color * (0.25 + 0.75 * diffuse), 1.0);
}