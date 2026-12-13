# osber2 (arby's edition)

a stupidly light roblox launcher for linux.
it runs the android version of roblox through waydroid. i spent  4 hours on ts oh myy gooood

## what u need

- linux with apt, dnf, pacman or zypper
- a kernel with binder (on arch use `linux-zen` idfk)
- wayland (on x11 it tries to use `cage`)
- sudo and internet

## get it

grab the `osber2` artifact from the actions/releases tab and

```
unzip osber2.zip
chmod +x osber2
./osber2
```

don't run it with sudo bc the file asks when it needs it

## first run

it installs waydroid and the play store image for you. google makes you do some of it:

1. register the device id it prints at https://www.google.com/android/uncertified
2. wait a few minutes, then hit enter
3. sign in to the play store and hit install?!?!!

## commands

run `./osber2` for the prompt, or `./osber2 <command>`.

| command | what it does |
| --- | --- |
| `go` | install whats missing, play |
| `setup` | just waydroid and friends |
| `get` | just roblox from the play store |
| `install <apks>` | shove your own apks in |
| `join <placeid>` | hop in a game |
| `link <roblox://...>` | open a roblox link |
| `stop` | kill androd |
| `check` | see whats broken |
| `log` | logcat, ctrl+c to leave |
| `help` | list commands |
| `quit` | leave the window i think i cant remember |

## IF its broken

- run `./osber2 check`
- android never wakes up: look in `~/.osber2.log`
- roblox crashes: run `./osber2 log`

not made or endorsed by Roblox Corporation.

Made by StuPendulum Core Technologies
