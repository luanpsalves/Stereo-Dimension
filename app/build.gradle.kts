plugins { id("com.android.application") }
android {
    namespace = "com.luanpsalves.stereodimension"
    compileSdk = 36
    ndkVersion = "29.0.14206865"
    defaultConfig {
        applicationId = "com.luanpsalves.stereodimension"
        minSdk = 29
        targetSdk = 35
        versionCode = 1
        versionName = "0.1.0"
        externalNativeBuild { cmake { arguments += listOf("-DANDROID_STL=c++_shared"); cppFlags += listOf("-std=c++17") } }
    }
    buildTypes { debug { isJniDebuggable = true }; release { isMinifyEnabled = false } }
    buildFeatures { prefab = true }
    externalNativeBuild { cmake { path = file("src/main/cpp/CMakeLists.txt"); version = "3.31.5" } }
    compileOptions { sourceCompatibility = JavaVersion.VERSION_17; targetCompatibility = JavaVersion.VERSION_17 }
}
dependencies {
    implementation("org.androidaudioplugin:androidaudioplugin:0.11.1")
    implementation("org.androidaudioplugin:androidaudioplugin-ui-compose-app:0.11.1")
    implementation("org.androidaudioplugin:androidaudioplugin-ui-web:0.11.1")
    implementation("org.androidaudioplugin:androidaudioplugin-lv2:0.6.1")
}
