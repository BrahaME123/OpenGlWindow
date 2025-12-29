#version 330 core
in vec3 WorldPos;
out vec4 FragColor;

uniform vec3 cameraPos;


float gridLine(float coord, float spacing, float thickness){
	float grid = abs(fract(coord / spacing - 0.5));
	return 1.0 - smoothstep(0.0,thickness,grid);
}
void main(){
	float minor = max(
		gridLine(WorldPos.x, 0.1, 0.0025),
		gridLine(WorldPos.z, 0.1, 0.0025)

	);

	float major = max(
		gridLine(WorldPos.x, 1.0, 0.005),
		gridLine(WorldPos.z, 1.0, 0.005)
		
	);


	float dist = length(WorldPos.xz - cameraPos.xz  );
	float fade = clamp(1.0 - dist / 100.0 , 0.0 , 1.0 );

	vec3 baseColor = vec3(0.0);
	vec3 majorColor = vec3(2.0);

	vec3 color = mix(baseColor,majorColor,major);
	float alpha = (minor * 0.25 + major) * fade;
	FragColor = vec4(color,alpha);
}

