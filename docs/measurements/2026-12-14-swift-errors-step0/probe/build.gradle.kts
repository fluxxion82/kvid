// Throwaway probe for step 0 of docs/plans/swift-errors.md. Same Kotlin, coroutines, JVM target and
// framework settings as kvid (static release framework, iOS 15.1, -Xexpect-actual-classes).
plugins { kotlin("multiplatform") version "2.5.0-Beta1" }

kotlin {
    jvmToolchain(17)
    jvm()
    iosSimulatorArm64 {
        binaries.framework {
            baseName = "Probe"
            isStatic = true
            freeCompilerArgs += "-Xoverride-konan-properties=osVersionMin.ios_simulator_arm64=15.1"
        }
    }
    compilerOptions { freeCompilerArgs.add("-Xexpect-actual-classes") }
    sourceSets {
        commonMain.dependencies { implementation("org.jetbrains.kotlinx:kotlinx-coroutines-core:1.11.0") }
    }
}
