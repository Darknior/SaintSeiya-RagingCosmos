$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path -Parent $PSScriptRoot
$source = Join-Path $root 'art-source/temple4A-road'
$target = Join-Path $root 'bgs/temple4A-road'

# Normalize imported alpha to OpenBOR's transparent-pixel convention.
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
using System.Collections.Generic;
using System.Linq;
public static class CancerRouteImport {
    class Bin {
        public int Key, Count;
        public long R, G, B;
        public double Red { get { return (double)R/Count; } }
        public double Green { get { return (double)G/Count; } }
        public double Blue { get { return (double)B/Count; } }
    }
    class Box {
        public List<Bin> Bins;
        public int Axis;
        public double Span, Weight;
        public Box(List<Bin> bins) {
            Bins = bins;
            Weight = bins.Sum(x => (double)x.Count);
            double r = bins.Max(x=>x.Red)-bins.Min(x=>x.Red);
            double g = bins.Max(x=>x.Green)-bins.Min(x=>x.Green);
            double b = bins.Max(x=>x.Blue)-bins.Min(x=>x.Blue);
            Axis = r>=g && r>=b ? 0 : g>=b ? 1 : 2;
            Span = Math.Max(r,Math.Max(g,b));
        }
        public double Score { get { return Bins.Count>1 ? Span*Math.Sqrt(Weight) : -1; } }
        public Color Color {
            get {
                return Color.FromArgb(255,(int)(Bins.Sum(x=>x.R)/Weight+0.5),
                    (int)(Bins.Sum(x=>x.G)/Weight+0.5),(int)(Bins.Sum(x=>x.B)/Weight+0.5));
            }
        }
    }
    // Add a 1000 px span at the crown of the intact arch, clear of the old pits.
    // The broken edges sit at x=1340 in this local frame. Only their immediate
    // surroundings are fitted to the jump distance, leaving the old deck at scale.
    public static Bitmap Crossing(Bitmap oldArt, Bitmap ruins, int gap, bool reverse) {
        const int join=840, extra=1000, centre=join+extra/2;
        using(Bitmap deck=new Bitmap(1955,486)){
            using(Graphics g=Graphics.FromImage(deck)){
                g.InterpolationMode=System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
                g.PixelOffsetMode=System.Drawing.Drawing2D.PixelOffsetMode.Half;
                g.DrawImage(oldArt,new Rectangle(0,-72,1955,724),0,0,oldArt.Width,724,GraphicsUnit.Pixel);
            }
            Bitmap full=new Bitmap(deck.Width+extra,deck.Height);
            using(Graphics g=Graphics.FromImage(full)){
                g.CompositingMode=System.Drawing.Drawing2D.CompositingMode.SourceCopy;
                g.DrawImageUnscaled(deck,0,0);
                g.DrawImageUnscaled(deck,extra,0);
            }
            for(int x=join-36;x<join+extra+36;x++){
                int dx=x-centre;
                double u=Math.Abs(dx);
                // Inner 90 source pixels are the void. Match the arch centres at +/-512.
                double half=gap*0.5;
                double sample=u<=half ? u*45/half : 45+(u-half)*467/(500-half);
                int sx=1088+(int)Math.Round(dx<0 ? -sample : sample);
                int edge=Math.Min(x-join,join+extra-1-x);
                for(int y=0;y<486;y++){
                    Color c=ruins.GetPixel(sx,y+72);
                    if(edge<36){
                        Color old=deck.GetPixel(dx<0 ? x : x-extra,y);
                        if(c.A!=old.A) {
                            if(edge<0)c=old;
                        } else if(c.A>0){
                            int weight=Math.Max(0,Math.Min(72,edge+36));
                            c=Color.FromArgb((c.R*weight+old.R*(72-weight))/72,
                                (c.G*weight+old.G*(72-weight))/72,
                                (c.B*weight+old.B*(72-weight))/72);
                        }
                    }
                    full.SetPixel(x,y,c);
                }
            }
            if(reverse)full.RotateFlip(RotateFlipType.RotateNoneFlipX);
            return full;
        }
    }
    static int Key(int r,int g,int b) { return ((r>>3)<<10)|((g>>3)<<5)|(b>>3); }
    // Each strip joins the paving and the supporting stonework across one
    // overlap. Clip in world coordinates so a panel boundary cannot split a seam.
    static void DrawApproaches(Bitmap tile, int origin, Bitmap atlas) {
        int[] centres={1410,4145,5745,8480};
        int height=atlas.Height/centres.Length;
        using(Graphics g=Graphics.FromImage(tile)){
            g.InterpolationMode=System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
            g.PixelOffsetMode=System.Drawing.Drawing2D.PixelOffsetMode.Half;
            for(int i=0;i<centres.Length;i++){
                int left=centres[i]-atlas.Width/2-origin;
                if(left>=tile.Width || left+atlas.Width<=0)continue;
                Rectangle dest=new Rectangle(left,tile.Height-height,atlas.Width,height);
                Rectangle strip=new Rectangle(0,i*height,atlas.Width,height);
                g.DrawImage(atlas,dest,strip,GraphicsUnit.Pixel);
            }
        }
    }
    public static Bitmap Index(Bitmap source, int origin, Bitmap atlas) {
        Rectangle bounds = new Rectangle(0,0,source.Width,source.Height);
        BitmapData data = source.LockBits(bounds,ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
        int stride=data.Stride;
        byte[] raw=new byte[stride*source.Height];
        Marshal.Copy(data.Scan0,raw,0,raw.Length);
        source.UnlockBits(data);
        Bin[] histogram=new Bin[32768];
        for(int y=0;y<source.Height;y++) for(int x=0;x<source.Width;x++){
            int i=y*stride+x*4;
            if(raw[i+3]<128)continue;
            int b=raw[i],g=raw[i+1],r=raw[i+2],key=Key(r,g,b);
            Bin h=histogram[key];
            if(h==null)histogram[key]=h=new Bin{Key=key};
            h.Count++;h.R+=r;h.G+=g;h.B+=b;
        }
        List<Box> boxes=new List<Box>{new Box(histogram.Where(x=>x!=null).ToList())};
        while(boxes.Count<255){
            Box best=boxes.OrderByDescending(x=>x.Score).First();
            if(best.Score<0)break;
            boxes.Remove(best);
            List<Bin> sorted=best.Bins.OrderBy(x=>best.Axis==0?x.Red:best.Axis==1?x.Green:x.Blue).ToList();
            int k=0;double sum=0;
            while(k<sorted.Count-1 && sum<best.Weight/2){sum+=sorted[k].Count;k++;}
            k=Math.Max(1,Math.Min(sorted.Count-1,k));
            boxes.Add(new Box(sorted.GetRange(0,k)));
            boxes.Add(new Box(sorted.GetRange(k,sorted.Count-k)));
        }
        Bitmap result=new Bitmap(source.Width,source.Height,PixelFormat.Format8bppIndexed);
        ColorPalette palette=result.Palette;
        palette.Entries[0]=Color.FromArgb(0,0,0,0);
        for(int i=1;i<palette.Entries.Length;i++)
            palette.Entries[i]=i<=boxes.Count?boxes[i-1].Color:Color.Black;
        result.Palette=palette;
        // Fit the junctions to the existing panel palette. Keep all previously
        // mapped colors unchanged, including the temple and the pits.
        DrawApproaches(source,origin,atlas);
        data=source.LockBits(bounds,ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
        Marshal.Copy(data.Scan0,raw,0,raw.Length);
        source.UnlockBits(data);
        for(int i=0;i<raw.Length;i+=4){
            if(raw[i+3]<128)continue;
            int key=Key(raw[i+2],raw[i+1],raw[i]);
            if(histogram[key]==null)
                histogram[key]=new Bin{Key=key,Count=1,R=raw[i+2],G=raw[i+1],B=raw[i]};
        }
        byte[] lookup=new byte[32768];
        foreach(Bin bin in histogram){
            if(bin==null)continue;
            int best=1;double distance=double.MaxValue;
            for(int j=1;j<=boxes.Count;j++){
                Color c=palette.Entries[j];
                double dr=bin.Red-c.R,dg=bin.Green-c.G,db=bin.Blue-c.B;
                double d=dr*dr+dg*dg+db*db;
                if(d<distance){distance=d;best=j;}
            }
            lookup[bin.Key]=(byte)best;
        }
        BitmapData destination=result.LockBits(bounds,ImageLockMode.WriteOnly,PixelFormat.Format8bppIndexed);
        byte[] indexed=new byte[destination.Stride*source.Height];
        for(int y=0;y<source.Height;y++)for(int x=0;x<source.Width;x++){
            int i=y*stride+x*4;
            if(raw[i+3]>=128)indexed[y*destination.Stride+x]=lookup[Key(raw[i+2],raw[i+1],raw[i])];
        }
        Marshal.Copy(indexed,0,destination.Scan0,indexed.Length);
        result.UnlockBits(destination);
        return result;
    }
    // Sampled from the rose-stone color pass. Preserve the existing sprite's
    // pixel positions and lighting instead of replacing its outline or paving.
    static readonly int[] Limestone = {
        0x180a1f, 0x21192a, 0x362437, 0x4e3144, 0x663e54, 0x7f4c5e,
        0x975a69, 0xac6974, 0xc0787f, 0xd28989, 0xe09993, 0xedab9e,
        0xf6bea9, 0xfad1b8, 0xfce5ca, 0xfdf5e0, 0xfff9ec
    };
    static void TintTemple(byte[] pixels, int stride) {
        // Source coordinates: roof and colonnades, then podium and staircase.
        for(int y=0;y<334;y++) {
            int left = y<106 ? 1130 : y<254 ? 1176 : 1108-(y-254);
            int right = y<106 ? 1965 : y<254 ? 1908 : 1870-(y-254);
            if(y>=326) { left=1380; right=1720; }
            for(int x=left;x<right;x++) {
                int i=y*stride+4*x;
                if(pixels[i+3]==0)continue;
                int b=pixels[i], g=pixels[i+1], r=pixels[i+2];
                // Leave warm rocks and vegetation in front of the podium intact.
                if(r-g>29 || g-b>25)continue;
                int value=Math.Max(0,((54*r+183*g+19*b)>>8)-8);
                int lo=Limestone[value>>4], hi=Limestone[(value>>4)+1];
                int f=value&15;
                for(int c=0;c<3;c++){
                    int color=((lo>>(8*c))&255)*(16-f)+((hi>>(8*c))&255)*f;
                    pixels[i+c]=(byte)((color*7+16*pixels[i+c]+64)/128);
                }
            }
        }
    }
    public static Bitmap Normalize(string path, bool temple=false) {
        using (Bitmap original = new Bitmap(path)) {
            Bitmap result = new Bitmap(original.Width, original.Height, PixelFormat.Format32bppArgb);
            using (Graphics g = Graphics.FromImage(result)) {
                g.CompositingMode = System.Drawing.Drawing2D.CompositingMode.SourceCopy;
                g.DrawImageUnscaled(original, 0, 0);
            }
            Rectangle bounds = new Rectangle(0, 0, result.Width, result.Height);
            BitmapData data = result.LockBits(bounds, ImageLockMode.ReadWrite, PixelFormat.Format32bppArgb);
            byte[] pixels = new byte[data.Stride * data.Height];
            Marshal.Copy(data.Scan0, pixels, 0, pixels.Length);
            for (int i = 0; i < pixels.Length; i += 4) {
                int b = pixels[i], g = pixels[i+1], r = pixels[i+2], a = pixels[i+3];
                // Remove low-alpha matte residue rather than baking saturated fringes into the panel.
                if (a < 128 || (a < 230 && ((r > 200 && b > 180 && g < 70) || (r > 200 && g < 55 && b < 60) || (b > 220 && r < 80 && g < 90)))) {
                    pixels[i] = pixels[i+1] = pixels[i+2] = pixels[i+3] = 0;
                } else {
                    pixels[i+3] = 255;
                }
            }
            if(temple)TintTemple(pixels,data.Stride);
            Marshal.Copy(pixels, 0, data.Scan0, pixels.Length);
            result.UnlockBits(data);
            return result;
        }
    }
}
'@

$bridge = [CancerRouteImport]::Normalize((Join-Path $source 'bridge.png'))
$island = [CancerRouteImport]::Normalize((Join-Path $source 'plateau.png'))
$temple = [CancerRouteImport]::Normalize((Join-Path $source 'cancer.png'),$true)
$canvas = [Drawing.Bitmap]::new(10100,486,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
$g = [Drawing.Graphics]::FromImage($canvas)
$g.Clear([Drawing.Color]::Transparent)
$g.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::NearestNeighbor
$g.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::Half
$g.CompositingMode = [Drawing.Drawing2D.CompositingMode]::SourceOver

function Part($bmp,[int]$x,[int]$width,[int]$sy,[int]$sh,[int]$dy,[int]$dh) {
    $g.DrawImage($bmp,[Drawing.Rectangle]::new($x,$dy,$width,$dh),[Drawing.Rectangle]::new(0,$sy,$bmp.Width,$sh),[Drawing.GraphicsUnit]::Pixel)
}

# Broken spans: the centres at x=2640 and 7250 match the native full-depth pits.
$ruins = [CancerRouteImport]::Normalize((Join-Path $source 'breach.png'))
$first = [CancerRouteImport]::Crossing($bridge,$ruins,60,$false)
$second = [CancerRouteImport]::Crossing($bridge,$ruins,68,$true)
$g.DrawImageUnscaled($first,1300,0)
$g.DrawImageUnscaled($second,5635,0)
$first.Dispose()
$second.Dispose()
$ruins.Dispose()

# Draw mountains over the bridge ends, embedding the masonry into each cliff.
function Landing($bmp,[int]$x,[int]$width) {
    Part $bmp $x $width 0 280 -34 280
    Part $bmp $x $width 280 120 246 132
    Part $bmp $x $width 400 324 378 324
}
Landing $island -300 1820
$island.RotateFlip([Drawing.RotateFlipType]::RotateNoneFlipX)
Landing $island 4035 1820

# Preserve full V-shaped roof and dome; align the temple forecourt with both bridges.
Part $temple 8370 1900 0 330 0 246
Part $temple 8370 1900 330 90 246 132
Part $temple 8370 1900 420 304 378 304
$g.Dispose()

# Equal width native panels prevent exceeding the renderer's texture dimensions.
$approaches = [Drawing.Bitmap]::new((Join-Path $source 'approaches.png'))
for ($i=0; $i -lt 5; $i++) {
    $clip = [Drawing.Rectangle]::new($i*2020,0,2020,486)
    $tile = $canvas.Clone($clip,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $indexed=[CancerRouteImport]::Index($tile,$clip.X,$approaches)
    $indexed.Save((Join-Path $target ("route-{0}.png" -f $i)),[Drawing.Imaging.ImageFormat]::Png)
    $indexed.Dispose()
    $tile.Dispose()
}
$approaches.Dispose()
$canvas.Dispose()
$bridge.Dispose()
$island.Dispose()
$temple.Dispose()
