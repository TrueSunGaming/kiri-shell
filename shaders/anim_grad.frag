#version 440

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec4 seedColor;
    float hueSpreadDegrees;
    float time;
    float noiseScale;
    vec2 resolution;
};

vec3 gradientHash(vec3 cellPosition) {
    vec3 hashed = fract(cellPosition * vec3(0.1031, 0.1030, 0.0973));
    hashed += dot(hashed, hashed.yxz + 33.33);
    return fract((hashed.xxy + hashed.yxx) * hashed.zyx) * 2.0 - 1.0;
}

float perlinNoise(vec3 samplePosition) {
    vec3 cell = floor(samplePosition);
    vec3 local = fract(samplePosition);
    vec3 smoothLocal = local * local * local * (local * (local * 6.0 - 15.0) + 10.0);

    float corner000 = dot(gradientHash(cell + vec3(0.0, 0.0, 0.0)), local - vec3(0.0, 0.0, 0.0));
    float corner100 = dot(gradientHash(cell + vec3(1.0, 0.0, 0.0)), local - vec3(1.0, 0.0, 0.0));
    float corner010 = dot(gradientHash(cell + vec3(0.0, 1.0, 0.0)), local - vec3(0.0, 1.0, 0.0));
    float corner110 = dot(gradientHash(cell + vec3(1.0, 1.0, 0.0)), local - vec3(1.0, 1.0, 0.0));
    float corner001 = dot(gradientHash(cell + vec3(0.0, 0.0, 1.0)), local - vec3(0.0, 0.0, 1.0));
    float corner101 = dot(gradientHash(cell + vec3(1.0, 0.0, 1.0)), local - vec3(1.0, 0.0, 1.0));
    float corner011 = dot(gradientHash(cell + vec3(0.0, 1.0, 1.0)), local - vec3(0.0, 1.0, 1.0));
    float corner111 = dot(gradientHash(cell + vec3(1.0, 1.0, 1.0)), local - vec3(1.0, 1.0, 1.0));

    return mix(
        mix(mix(corner000, corner100, smoothLocal.x), mix(corner010, corner110, smoothLocal.x), smoothLocal.y),
        mix(mix(corner001, corner101, smoothLocal.x), mix(corner011, corner111, smoothLocal.x), smoothLocal.y),
        smoothLocal.z
    );
}

vec3 srgbToLinear(vec3 srgbColor) {
    vec3 lowRange = srgbColor / 12.92;
    vec3 highRange = pow((srgbColor + 0.055) / 1.055, vec3(2.4));
    return mix(lowRange, highRange, step(vec3(0.04045), srgbColor));
}

vec3 linearToSrgb(vec3 linearColor) {
    vec3 lowRange = linearColor * 12.92;
    vec3 highRange = 1.055 * pow(max(linearColor, vec3(0.0)), vec3(1.0 / 2.4)) - 0.055;
    return mix(lowRange, highRange, step(vec3(0.0031308), linearColor));
}

vec3 linearRgbToOklch(vec3 linearColor) {
    float lmsL = 0.4122214708 * linearColor.r + 0.5363325363 * linearColor.g + 0.0514459929 * linearColor.b;
    float lmsM = 0.2119034982 * linearColor.r + 0.6806995451 * linearColor.g + 0.1073969566 * linearColor.b;
    float lmsS = 0.0883024619 * linearColor.r + 0.2817188376 * linearColor.g + 0.6299787005 * linearColor.b;

    float lmsRootL = pow(max(lmsL, 0.0), 1.0 / 3.0);
    float lmsRootM = pow(max(lmsM, 0.0), 1.0 / 3.0);
    float lmsRootS = pow(max(lmsS, 0.0), 1.0 / 3.0);

    float labLightness = 0.2104542553 * lmsRootL + 0.7936177850 * lmsRootM - 0.0040720468 * lmsRootS;
    float labA = 1.9779984951 * lmsRootL - 2.4285922050 * lmsRootM + 0.4505937099 * lmsRootS;
    float labB = 0.0259040371 * lmsRootL + 0.7827717662 * lmsRootM - 0.8086757660 * lmsRootS;

    return vec3(labLightness, sqrt(labA * labA + labB * labB), atan(labB, labA));
}

vec3 oklchToLinearRgb(vec3 oklchColor) {
    float labA = oklchColor.y * cos(oklchColor.z);
    float labB = oklchColor.y * sin(oklchColor.z);

    float lmsRootL = oklchColor.x + 0.3963377774 * labA + 0.2158037573 * labB;
    float lmsRootM = oklchColor.x - 0.1055613458 * labA - 0.0638541728 * labB;
    float lmsRootS = oklchColor.x - 0.0894841775 * labA - 1.2914855480 * labB;

    float lmsL = lmsRootL * lmsRootL * lmsRootL;
    float lmsM = lmsRootM * lmsRootM * lmsRootM;
    float lmsS = lmsRootS * lmsRootS * lmsRootS;

    return vec3(
        4.0767416621 * lmsL - 3.3077115913 * lmsM + 0.2309699292 * lmsS,
        -1.2684380046 * lmsL + 2.6097574011 * lmsM - 0.3413193965 * lmsS,
        -0.0041960863 * lmsL - 0.7034186147 * lmsM + 1.7076147010 * lmsS
    );
}

bool isInGamut(vec3 linearColor) {
    return all(greaterThanEqual(linearColor, vec3(-0.0000001))) &&
           all(lessThanEqual(linearColor, vec3(1.0000001)));
}

vec3 clipOklchToGamut(vec3 oklchColor) {
    vec3 boundedOklch = vec3(clamp(oklchColor.x, 0.0, 1.0), max(oklchColor.y, 0.0), oklchColor.z);
    if (isInGamut(oklchToLinearRgb(boundedOklch))) return boundedOklch;

    float lowChroma = 0.0;
    float highChroma = boundedOklch.y;
    for (int iteration = 0; iteration < 12; ++iteration) {
        float candidateChroma = 0.5 * (lowChroma + highChroma);
        if (isInGamut(oklchToLinearRgb(vec3(boundedOklch.x, candidateChroma, boundedOklch.z)))) {
            lowChroma = candidateChroma;
        } else {
            highChroma = candidateChroma;
        }
    }

    return vec3(boundedOklch.x, lowChroma, boundedOklch.z);
}

void main() {
    float aspectRatio = resolution.x / max(resolution.y, 1.0);
    vec2 surfacePosition = (qt_TexCoord0 - 0.5) * vec2(aspectRatio, 1.0) * noiseScale;
    float morphTime = time * 0.25;

    float primaryNoise = perlinNoise(vec3(surfacePosition, morphTime)) * 0.7;
    float detailNoise = perlinNoise(vec3(surfacePosition * 2.07, morphTime * 1.6) + vec3(13.7, 7.3, 0.0)) * 0.3;
    float hueNoise = clamp((primaryNoise + detailNoise) * 1.4, -1.0, 1.0);

    float seedAlpha = seedColor.a;
    vec3 straightSeedRgb = seedAlpha > 0.0001 ? clamp(seedColor.rgb / seedAlpha, 0.0, 1.0) : vec3(0.0);
    vec3 seedOklch = linearRgbToOklch(srgbToLinear(straightSeedRgb));
    float hueOffsetRadians = hueNoise * hueSpreadDegrees * 0.01745329252;
    vec3 animatedOklch = vec3(seedOklch.x, seedOklch.y, seedOklch.z + hueOffsetRadians);

    vec3 clippedOklch = clipOklchToGamut(animatedOklch);
    vec3 animatedRgb = clamp(linearToSrgb(oklchToLinearRgb(clippedOklch)), 0.0, 1.0);
    fragColor = vec4(animatedRgb * seedAlpha * qt_Opacity, seedAlpha * qt_Opacity);
}
