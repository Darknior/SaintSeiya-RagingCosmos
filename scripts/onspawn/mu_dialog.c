void main()
{
    // A newer instruction takes over when two timed panels coexist.
    setglobalvar("mu_dialog_until", NULL());
    setglobalvar("mu_dialog_owner", getlocalvar("self"));
}
