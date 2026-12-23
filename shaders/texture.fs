#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// texture sampler
uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture2;
uniform sampler2D texture3;

// 视口索引
uniform int index_view;//index_view 为4时代表四窗模式

void main()
{
    float x = TexCoord.x;
    float y = TexCoord.y;
    float off = 0.001;

    if(index_view == 0)
    {
        vec2 pos = vec2(x, y);
        FragColor = texture(texture0, pos);
    } 
    else if(index_view == 1)
    {
        vec2 pos = vec2(x, y);
        FragColor = texture(texture1, pos);
    }
    else if(index_view == 2)
    {
        vec2 pos = vec2(x, y);
        FragColor = texture(texture2, pos);
    }
    else if(index_view == 3)
    {
        vec2 pos = vec2(x, y);
        FragColor = texture(texture3, pos);
    }
    else 
    {
		
		if (x < 0.5 - off && y < 0.5 - off) 
        {
            vec2 pos = vec2(x, y) * 2.0;
            FragColor = texture(texture1, pos);
        } 
        else if (x < 0.5 - off && y > 0.5 + off) 
        {
            vec2 pos = vec2(x, y - 0.5) * 2.0;
            FragColor = texture(texture0, pos);
        } 
        else if (x > 0.5 + off && y < 0.5 - off)
        {
            vec2 pos = vec2(x - 0.5, y) * 2.0;
            FragColor = texture(texture2, pos);
        } 
        else if (x > 0.5 + off && y > 0.5 + off)
        {
            vec2 pos = vec2(x - 0.5, y - 0.5) * 2.0;
            FragColor = texture(texture3, pos);
        } 
        else
        {
            FragColor = vec4(1.0, 1.0, 1.0, 1.0);
        }
    }
}