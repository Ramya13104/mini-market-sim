pipeline {
    agent any

    options {
        timestamps()
        disableConcurrentBuilds()
        buildDiscarder(logRotator(numToKeepStr: '20'))
    }

    triggers {
        pollSCM('H/2 * * * *')
    }

    environment {
        BUILD_DIR  = 'build'
        BUILD_TYPE = 'Release'
    }

    stages {
        stage('Checkout') {
            steps {
                checkout scm
            }
        }

        stage('Configure') {
            steps {
                sh 'cmake -S . -B ${BUILD_DIR} -G Ninja -DCMAKE_BUILD_TYPE=${BUILD_TYPE}'
            }
        }

        stage('Build') {
            steps {
                sh 'cmake --build ${BUILD_DIR} --parallel'
            }
        }

        stage('Test') {
            steps {
                sh 'ctest --test-dir ${BUILD_DIR} --output-on-failure'
            }
        }

        stage('Run Simulator') {
            steps {
                sh './${BUILD_DIR}/simulator 10 | tee simulator_output.txt'
            }
        }

        stage('Archive') {
            steps {
                archiveArtifacts artifacts: 'build/simulator, simulator_output.txt', fingerprint: true
            }
        }
    }

    post {
        success { echo 'Pipeline succeeded' }
        failure { echo 'Pipeline failed - check the stage logs above' }
        cleanup { cleanWs() }
    }
}