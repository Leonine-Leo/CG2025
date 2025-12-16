#version 330 core
//combine the lab7,8,9
in vec3 col;
in vec3 nor;
in vec3 FragPos;
in vec2 tex;

uniform vec3 lightColour;
uniform vec3 lightDirection;
uniform vec3 lightPos;
uniform vec3 camPos;
uniform sampler2D Texture;
uniform int dLight;
uniform int pLight;
uniform int sLight;
uniform int lightType;

out vec4 fragColour;

float CalculateDirectionalIllumination()
{
    float amb = 0.8f;

    vec3 Nnor = normalize(nor);
    vec3 Ntolight = normalize(-lightDirection);
    float diff = max(dot(Nnor, Ntolight), 0.f);

    vec3 Nfromlight = normalize(lightDirection);
    vec3 refDir = reflect(Nfromlight, Nnor);
    vec3 camDir = normalize(camPos - FragPos);
    float spec = pow(max(dot(camDir, refDir), 0.f), 128);

    float i = amb + diff + spec;

    return i;
}

float CalculatePositionalIllumination()
{
    float amb = 1.f;

    vec3 Nnor = normalize(nor);
    vec3 NToLight = normalize(lightPos - FragPos);
    float diff = max(dot(Nnor, NToLight), 0.f);

    vec3 NFromLight = -NToLight;
    vec3 refDir = reflect(NFromLight, Nnor);
    vec3 NcamDir = normalize(camPos - FragPos);
    float spec = pow(max(dot(NcamDir, refDir), 0.f), 128);

    float d = length(lightPos - FragPos);
    float c = 1.5f;
    float l = .05f;
    float q = .02f;
    float att = 1.f / (c + (l*d) + (q*(d*d)));

    float i = (amb + diff + spec) * att;

    return i;
}


float CalculateSpotIllumination()
{
    float amb = 1.f;

    vec3 Nnor = normalize(nor);
    vec3 NToLight = normalize(lightPos - FragPos);
    float diff = max(dot(Nnor, NToLight), 0.f);

    vec3 NFromLight = -NToLight;
    vec3 refDir = reflect(NFromLight, Nnor);
    vec3 NcamDir = normalize(camPos - FragPos);
    float spec = pow(max(dot(NcamDir, refDir), 0.f), 128);

    float d = length(lightPos - FragPos);
    float c = 1.5f;
    float l = .05f;
    float q = .02f;
    float att = 1.f / (c + (l*d) + (q*(d*d)));

    float phi = cos(radians(15.f));
    vec3 NSpotDir = normalize(lightDirection);
    float theta = dot(NFromLight, NSpotDir);

    float i;
    if(theta > phi)
    {
        i = (amb + diff + spec) * att;
    }
    else
    {
        i = (amb) * att;
    }

    return i;
}

//handle 4 conditions: directional light, positional light, spot light, and no light
void main()
{
    vec4 textureColor = texture(Texture, tex);
    float phong;
    vec3 textureColor3 = textureColor.rgb;
    if (lightType == 1)
    {
        phong = CalculateDirectionalIllumination();
        textureColor3 = phong * textureColor3 * lightColour;
    }
    else if (lightType == 2)
    {
        phong = CalculatePositionalIllumination();
        textureColor3 = phong * textureColor3 * lightColour;

    }
    else if (lightType == 3)
    {
        phong = CalculateSpotIllumination();
        textureColor3 = phong * textureColor3 * lightColour;
    } else {
        textureColor3 = textureColor3 * lightColour;
    }
    fragColour = vec4(textureColor3, textureColor.a);

}
