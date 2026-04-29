#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;

// luz direccional
vec3 lightDir = normalize(vec3(-1.0, -1.0, -1.0));

// color del objeto
vec3 objectColor = vec3(1.0, 0.2, 0.2);

// color de la luz
vec3 lightColor = vec3(1.0);

void main()
{
    // DIFUSA
    float diff = max(dot(normalize(Normal), -lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // AMBIENTE
    vec3 ambient = 0.2 * lightColor;

    vec3 result = (ambient + diffuse) * objectColor;

    FragColor = vec4(result, 1.0);
}