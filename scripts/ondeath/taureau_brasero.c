void main(){
 void self = getlocalvar("self");
 int i; int count = openborvariant("count_entities");
 void e;
 for(i=0;i<count;i++){
  e=getentity(i);
  if(e!=NULL() && e!=self){
   if(getentityproperty(e,"name")=="brasero_taureau"){
    if(getentityproperty(e,"x")==getentityproperty(self,"x") && getentityproperty(e,"z")==getentityproperty(self,"z")){
     killentity(e); return;
    }
   }
  }
 }
}
