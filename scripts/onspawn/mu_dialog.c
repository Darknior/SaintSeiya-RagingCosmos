#import "data/scripts/library/live_entity.c"
#import "data/scripts/library/safe_expire.c"

void main()
{
    void previous = liveEntity(getglobalvar("mu_dialog_owner"));
    void self = getlocalvar("self");
    if(previous != NULL() && previous != self)expireEntity(previous);
    setglobalvar("mu_dialog_until", NULL());
    setglobalvar("mu_dialog_owner", self);
}
