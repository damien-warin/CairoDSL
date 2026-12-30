#include "rotate.cairo";
#setoutputsize(1024, 768);

setbgcolor(white());

setfont("arial", "normal", "normal");
setfontsize(50);
setlinewidth(5);
settextcolor(red());


labels=["10 %", "20 %", "30 %", "40 %", "50 %", "60 %", "70 %", "80 %", "90 %", "100 %"];
message("Labels :", labels);
center=getoutputsize() / 2;
center=center+concat(0, center[$output_height]/2);

color(black())
{
	rayon=center[$output_height] * 0.8;
	arc(center[$output_width], center[$output_height], rayon, radians(180), 0);
	lineto(center[$output_width]-1*(rayon+getlinewidth()/2), center[$output_height]);
}



nb=getsize(labels);
color(black())
{
	for(i=[1:nb:1])
	{
		rotate_angle=180*(i-1)/nb;
		rotate_angle_text=rotate_angle+180/(2*nb);
		rotate_around(center, radians(rotate_angle_text))
		{
			tsize=gettextextents(labels[i-1]);
			rmin=tsize[3]/(2*sin(radians(180/(2*nb))));
			dfromcenter=(((rayon-rmin)/2 + rmin)+tsize[2]/2);
			unset(textorg);
			textorg = textorg << (center[$output_width] - dfromcenter) << (center[$output_height] + tsize[3]/2);
			textcenter = textorg + concat(tsize[2]/2, -tsize[3]/2);
			if(rotate_angle_text > 90)
			{
				rotate_around(textcenter, pi())
				{
					moveto(textorg);
					text(labels[i-1]);
				}
			}
			else
			{
				moveto(textorg);
				text(labels[i-1]);
			}
		}
		rotate_around(center, radians(rotate_angle))
		{
			moveto(center);
			lineto(center[$output_width]-1*(rayon+getlinewidth()/2), center[$output_height]);
		}
	}
}
