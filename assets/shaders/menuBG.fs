#version 330

// Input vertex attributes (from vertex shader)
in vec2 fragTexCoord;
in vec4 fragColor;

// Input uniform values
uniform sampler2D texture0;
uniform vec4 colDiffuse;

// Output fragment color
out vec4 finalColor;

uniform vec4 lightColor;
uniform vec4 darkColor;

void main()
{
    vec4 tc = texture(texture0, fragTexCoord);

    tc = mix(darkColor, lightColor, tc.g);

    finalColor = tc;
}