# yzvstcomponents

i use these components in my every vst project

it depends on my project [yzaudiolib](https://github.com/Yz0012/yzaudiolib)

of course, you can also use in your project

## how i use these components?

my vst project has a CMakeLists

i use `FetchContent` include to my vst project like this

```
FetchContent_Declare(
    yzvstcomponents
    GIT_REPOSITORY https://github.com/Yz0012/yzvstcomponents.git
    GIT_TAG        main
)
```

and run `cmake -S . -B build` on the parent folder of the build folder

that's all
