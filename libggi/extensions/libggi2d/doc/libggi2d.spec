
The GGI2D interface
-------------------

 Library
 -------
  
int	ggi2dInit(void);
	
	Initializes the libGGI2D library. 
	This MUST be called at startup.

void	ggi2dExit(void);

	Deinitializes the libGGI2D library.
	This MUST be called at exit.

 Functions to manipulate the current graphics context
 ----------------------------------------------------
 
int	ggi2dOpen(ggi_visual_t vis);

    Initialize a visual. 
    This MUST be called before any drawing.
    The default values of a visual are:
     arc mode:		GGI_ARC_SECTOR
     poly mode:		GGI_POLY_EVENODD
     line stipple:	normal line
     antialiasing:	no
     clipping rectangle:((0,0),(width,height)) 
     drawcolor:		0
     fillcolor:		0
     texture:		none
     operator:		GGI_SET
     alpha:		100%

void	ggi2dClose(ggi_visual_t vis);

    End drawing on the visual.

void	ggi2dReset(ggi_visual vis);

    Reset the visual to the default values (as listed above).

void	ggiSetClip(ggi_visual_t vis, int x1, int y1, int x2, int y2);

    Set the clipping rectangle. ((x1,y1),(x2,y2)) is clipped
    to the visuals size.
    A pixel (x,y) lies inside the clipping rectangle
    if (x >= x1 && y >= y1 && x < x2 && y < y2).
    ggiSetClip(dc, x, y, x, y) disables all drawing.
    
ggi_bool ggiPointVisible(ggi_visual_t vis, int x, int y);

    Returns true if the point (x,y) lies inside the clipping rectangle.

ggi_bool ggiRectVisible(ggi_visual_t vis, int x1, int y1, int x2, int y2);

    Returns true if the rectangle ((x1,y1),(x2,y2)) 
    is at least partially visible.

void	ggiSetArcMode(ggi_visual_t vis, ggi_arcmode mode);
ggi_arcmode ggiGetArcMode(ggi_visual_t vis);

    Set/Get the current arc drawing mode:
    GGI_ARC_SECTOR	draw a sector, start- and endpoint 
			are connect with the middlepoint
    GGI_ARC_SEGMENT	draw a segment, start- and endpoint are connect 

void	ggiSetPolyMode(ggi_visual_t vis, ggi_polymode mode);
ggi_polymode ggiGetPolyMode(ggi_visual_t vis);

    Set/Get the current polygon filling mode:
    GGI_POLY_EVENODD	even odd rule 
    GGI_POLY_WINDING	winding rule
    
    In general, the modes differ only in cases where a complex, 
    overlapping polygon must be filled (for example, a five-sided polygon 
    that forms a five-pointed star with a pentagon in the center). 
    In such cases, EVENODD mode fills every other enclosed region 
    within the polygon (that is, the points of the star), 
    but WINDING mode fills all regions (that is, the points and the pentagon). 

    When the fill mode is EVENODD, libGGI2D fills the area between 
    odd-numbered and even-numbered polygon sides on each scan line. 
    That is, libGGI2D fills the area between the first and second side, 
    between the third and fourth side, and so on. 

    When the fill mode is WINDING, libGGI2D fills any region that has 
    a nonzero winding value. This value is defined as the number 
    of times a pen used to draw the polygon would go around the region. 
    The direction of each edge of the polygon is important.

void	ggiSetLinePattern(ggi_visual_t vis, uint pattern[], uint size);
void	ggiGetLinePattern(ggi_visual_t vis, uint pattern[], uint *size);

    Set/Get the current line pattern.
    A normal line will be drawn if size is 0.

void	ggiSetAppendMode(ggi_visual_t vis, ggi_bool append);
ggi_bool ggiGetAppendMode(ggi_visual_t vis);

    Set/Get the current append mode.

void	ggiSetAntialias(ggi_visual_t vis, ggi_bool antialias);
ggi_bool ggiGetAntialias(ggi_visual_t vis);

    Set/Get the antialiasing mode.

void	ggiSetDrawColor(ggi_visual_t vis, ggi_pixel color);
ggi_pixel ggiGetDrawColor(ggi_visual_t vis);

    Set/Get the current drawing color.

void	ggiSetFillColor(ggi_visual_t vis, ggi_pixel color);
ggi_pixel ggiGetFillColor(ggi_visual_t vis);

    Set/Get the current filling color.

void	ggiSetFillTexture(ggi_visual_t vis, int refx, int refy, ggi_visual_t texture);

    Set the texture and the reference point (refx,refy).
    The color of a drawn pixel at (x,y) is now the texel at
    (abs(refx-x) mod texture.width, abs(refy-y) mod texture.height).

ggi_visual_t ggiGetFillTexture(ggi_visual_t vis, int *refx, int *refy);

    Get the current texture and reference point.
    Returns NULL and (0,0) if no texture is set.
    
void	ggiSetOperator(ggi_visual_t vis, ggi_operator operator);
ggi_operator ggiGetOperator(ggi_visual_t vis);

    Set/Get the current operator. 
    The following operators are defined:
    GGI_NOOP			dest = dest 
    GGI_INVERT			dest = ~dest 
    GGI_SET			dest = src 
    GGI_SET_INVERTED		dest = ~src 
    GGI_AND			dest = (dest & src)
    GGI_NAND			dest = ~(dest & src) 
    GGI_AND_REVERSE		dest = ~dest & src 
    GGI_AND_INVERTED		dest = dest & ~src 
    GGI_OR			dest = (dest | src) 
    GGI_NOR			dest = ~(dest | src)
    GGI_OR_REVERSE		dest = ~dest & src
    GGI_OR_INVERTED		dest = dest & ~src
    GGI_XOR			dest = (dest ^ src)
    GGI_EQUIV			dest = ~(dest ^ src) 
    GGI_ADD			dest = dest + src 
    GGI_SUB			dest = dest - src 
    
    GGI_NOOP disables drawing.
    
void	ggiSetAlpha(ggi_visual_t vis, ggi_alpha alpha);
ggi_alpha ggiGetAlpha(ggi_visual_t vis);

    Set/Get the current alpha value.
    The alpha value determines the transparency of a drawn pixel.
    An alpha value of 0 disables drawing. 
    
 Drawing functions
 -----------------

void	ggiPutPixel(ggi_visual_t vis, int x, int y, ggi_pixel color);
void	ggiDrawPixel(ggi_visual_t vis, int x, int y);

    Draw a pixel at (x,y).
    Warning: libGGI's ggiPutPixel and ggiDrawPixel are overwritten!

void	ggiDrawPixels(ggi_visual_t vis, ggi_coord coords[], uint count);

    Draw several pixels.

void	ggiScanLine(ggi_visual_t vis, int x1, int x2, int y);

    Fill a horizontal scanline between (x1,y) and (x2,y).
    
void	ggiScanLines(ggi_visual_t vis, int scanlines[], int starty, uint count);

    Fill several horizontal scanlines.
    "scanlines" is an array of "count" start- and endpoints (x1,x2).
    All scanlines from starty to starty+count will be filled.

void	ggiHLine(ggi_visual_t vis, int x1, int x2, int y);

    Draw a horizontal line from (x1,y) to (x2,y).

void	ggiVLine(ggi_visual_t vis, int x, int y1, int y2);

    Draw a vertical line from (x,y1) to (x,y2).

void	ggiDrawRect(ggi_visual_t vis, int x1, int y1, int x2, int y2);
void	ggiFillRect(ggi_visual_t vis, int x1, int y1, int x2, int y2);

    Draw/Fill the rectangle ((x1,y1),(x2,y2)). 

void	ggiLine(ggi_visual_t vis, int x1, int y1, int x2, int y2);
void	ggiLinef(ggi_visual_t vis, ggi_float x1, ggi_float y1,
			    ggi_float x2, ggi_float y2);

    Draw a line from (x1,y1) to (x2,y2).
    
void	ggiDrawLines(ggi_visual_t vis, ggi_line lines[], uint count);

    Draw several lines.

void	ggiDrawCircle(ggi_visual_t vis, int x, int y, uint r);
void	ggiFillCircle(ggi_visual_t vis, int x, int y, uint r);

    Draw/Fill a circle with radius r around (x,y).

void	ggiDrawEllipse(ggi_visual_t vis, int x, int y, uint rx, uint ry);
void	ggiFillEllipse(ggi_visual_t vis, int x, int y, uint rx, uint ry);

    Draw/Fill an ellipse with radius (rx,ry) around (x,y).

void	ggiDrawArc(ggi_visual_t vis, int x, int y, uint rx, uint ry,
	    	   ggi_float start, ggi_float end, ggi_bool close);
		   
    Draw an arc with radius (rx,ry) around (x,y) 
    between "start" and "end" (degree). If close is not GGI_FALSE
    the arc will be closed using the current arc drawing mode.
    
void	ggiFillArc(ggi_visual_t vis, int x, int y, uint rx, uint ry,
		   ggi_float start, ggi_float end);
		   
    Fill an arc with radius (rx,ry) around (x,y) between "start" and "end" 
    (degree) using the current arc drawing mode.
    
void	ggiBezier(ggi_visual_t vis, int x1, int y1, int x2, int y2,
			     int x3, int y3, int x4, int y4);
			     
    Draw a bezier curve.

void	ggiTrapezoid(ggi_visual_t vis, int xl1, int xr1, int y1,
				int xl2, int xr2, int y2);
				
    Fill a trapezoid.
    				
void	ggiTriangle(ggi_visual_t vis, int x1, int y1, int x2, int y2, int x3, int y3);

    Fill a triangle.

void	ggiDrawPoly(ggi_visual_t vis, ggi_coord coords[], uint count);
void	ggiFillPoly(ggi_visual_t vis, ggi_coord coords[], uint count);

    Draw/Fill a polygon using the current polygon filling mode. 

void	ggiFillPolys(ggi_visual_t vis, ggi_coord coords[], uint counts[], uint count);

    Fill several (overlapping) polygons using the current polygon filling mode.

 Blitting functions
 ------------------

void	ggiBlit(
		    ggi_visual_t vis, int dx, int dy,
		    ggi_visual_t src, int sx, int sy, int width, int height);
void	ggiStretchBlit(		    
		    ggi_visual_t dest, int dx, int dy, int dwidth, int dheight, 
		    ggi_visual_t src, int sx, int sy, int swidth, int sheight);
		    
    Copy the rectangular area ((sx,sy),(sx+width,sy+height)) 
    from "src" to (dx,dy).
    ggiStretchBlit() can scale the image.
		    
void	ggiBlitTrans(
		    ggi_visual_t dest, int dx, int dy, 
		    ggi_visual_t src, int sx, int sy, int width, int height, 
		    ggi_pixel transcol);
void	ggiStretchBlitTrans(		    
		    ggi_visual_t dest, int dx, int dy, int dwidth, int dheight,
		    ggi_visual_t src, int sx, int sy, int swidth, int sheight,
		    ggi_pixel transcol);
		    
    Copy the rectangular area ((sx,sy),(sx+width,sy+height)) 
    from "src" to (dx,dy). Pixels with color "transcol" are not drawn.
    ggiStretchBlitTrans() can scale the image.
	
void	ggiBlitOp(
		    ggi_visual_t dest, int dx, int dy, 
		    ggi_visual_t src1, ggi_visual_t src2, 
		    int sx, int sy, int width, int height, 
		    ggi_operator op);
void	ggiStretchBlitOp(		    
		    ggi_visual_t dest, int dx, int dy, int dwidth, int dheight,
		    ggi_visual_t src1, ggi_visual_t src2,
		    int sx, int sy, int swidth, int sheight,
		    ggi_operator op);

    Apply the operator "op" to all pixels of the rectangular areas
    ((sx,sy),(sx+width,sy+height)) of "src1" and "src2"
    and draw them only if the result is not 0.
    ggiStretchBlitOp() can scale the image.
		