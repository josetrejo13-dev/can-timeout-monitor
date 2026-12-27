pipeline {
    agent any

	triggers {
		pollSCM('H/5 * * * *')
	}	

    options {
        skipDefaultCheckout(true)
        disableConcurrentBuilds()
    }

    stages {
        stage('Checkout') {
            steps {
                deleteDir()
                checkout scm
            }
        }

        stage('Build and Test') {
            steps {
                sh 'bash ./ci.sh'
            }
        }
    }

    post {
        always {
            junit testResults: 'build/ci/results.xml',
                  allowEmptyResults: true
        }

        success {
            archiveArtifacts(
                artifacts: 'build/ci/can-monitor, build/ci/monitor-tests, build/ci/libmonitor.a',
                fingerprint: true
            )
        }
    }
}
