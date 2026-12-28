float ascentBound(float x, float z)
{
        float rise=7790-z;
        if(rise<0)rise=0;
        if(rise>7350)rise=7350;
        int tier=trunc(rise/735.0);
        float dz=rise-tier*735;
        int sign=1;
        if(tier%2==1)sign=-1;
        float origin=1000+sign*550;
        float offset=(origin-x)*sign;
        float nearEdge=370;
        float farEdge=-370;
        if(tier<10){
            // Same centre line and radius as the marble strips in ascent.png.
            // Their inner edges lie 35 and 18 pixels inside the outer radius.
            float ratio=(dz-165)/405.0;
            float run=35+1030*ratio;
            float radius=246+42*cos(ratio*6.283);
            // Leave room for the stance on either side of the foot anchor.
            nearEdge=run+radius-50;
            // Horizontal clearance for the uphill boot, including its height on the slope.
            float upperInset=112;
            farEdge=run-radius+upperInset;

            // Perspective staggers the two ends of each flight. Open each side
            // independently onto the flat landings, without clipping to rocks.
            if(dz<130){
                float foot=35-1030*35.0/405.0+196+42*cos(35.0*6.283/405.0);
                nearEdge=370+(foot-370)*dz/130.0;
            }else if(dz>570){
                nearEdge=1303+167*(dz-570)/165.0;
            }
            if(dz<205){
                float entry=35+1030*40.0/405.0-246+upperInset-42*cos(40.0*6.283/405.0);
                if(dz<155)farEdge=-370+120*dz/155.0;
                else farEdge=-250+(entry+250)*(dz-155)/50.0;
            }else if(dz>610){
                float exitEdge=1065+1030*40.0/405.0-246+upperInset-42*cos(445.0*6.283/405.0);
                farEdge=exitEdge+(730-exitEdge)*(dz-610)/125.0;
            }
        }
        // Left buttress of the Taurus forecourt, including stance clearance.
        // Taper into the last flight so the diagonal slide stays continuous.
        if(z<560){
            float west=1240;
            if(z<418)west=1240+(418-z)*1.25;
            else if(z<500)west=1240+(z-418)*0.20;
            else west=1256.4-(z-500)*1.2;
            if(x<west)x=west;
            offset=(origin-x)*sign;
        }
        if(offset>nearEdge)return origin-sign*nearEdge;
        if(offset<farEdge)return origin-sign*farEdge;
        return x;
}
